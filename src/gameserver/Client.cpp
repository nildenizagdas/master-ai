#include <asio.hpp>
#include <iostream>
#include <nlohmann/json.hpp>
#include "../../include/board/Board.hpp"
#include "../../include/ai/MasterAI.hpp"

using json = nlohmann::json;


int client() {
    try {
        // 1. Verbindung zum Server
        asio::io_context io;
        asio::ip::tcp::socket socket(io);
        socket.connect(asio::ip::tcp::endpoint(
            asio::ip::address::from_string("127.0.0.1"), 5555));

        // 2. Spieler-ID empfangen
        char player_id[4];
        socket.read_some(asio::buffer(player_id));
        int player = std::stoi(player_id);
        std::cout << "Verbunden als Spieler " << player << std::endl;

        // 3. "get"-Anfrage senden
        json get_request = "get";
        std::string get_request_str = get_request.dump() + "\n";
        socket.write_some(asio::buffer(get_request_str));
        // std::cout << "Sende initiale get-Anfrage" << std::endl;


        Board board;
        char server_msg[8192];

        while (true) {


            // 4. Server-Nachricht empfangen
            size_t bytes = socket.read_some(asio::buffer(server_msg));
            std::string msg_str(server_msg, bytes);
            json msg = json::parse(msg_str);
            // std::cout << "Empfangene Nachricht: " << msg.dump() << std::endl;
            if (msg["end"]) break;



            // 5. Nur handeln, wenn am Zug
            if ((msg["turn"] == "r" && player == 0) ||
                (msg["turn"] == "b" && player == 1) && msg["bothConnected"])
            {
                // 6. FEN parsen (ohne " r"/" b" am Ende)
                std::string fen = msg["board"].get<std::string>();
                fen = fen.substr(0, fen.find(' '));  // Remove turn indicator

                board.parseFEN(fen);
                // board.print();
                SearchResult result = searchBestMove(board, !player, std::min(2400, msg["time"].get<int>()-200), 0, true, true, true);
                Move m = result.bestMove;

                // 7. Zug im Server-Format senden
                json response = {
                    {"move",
                     std::string(1, 'A' + m.from_col) + std::to_string(m.from_row + 1) + "-" +
                     std::string(1, 'A' + m.to_col) + std::to_string(m.to_row + 1) + "-" +
                     std::max(std::to_string(m.height), std::to_string(1))}
                };
                std::string response_str = response.dump() + "\n";
                // std::cout << "Sende Zug: " << response_str  << std::endl;
                socket.write_some(asio::buffer(response_str));
            } else
            {
                socket.write_some(asio::buffer(get_request_str));
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        }
    } catch (std::exception& e) {
        std::cerr << "FEHLER: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}