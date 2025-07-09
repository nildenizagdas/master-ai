#include <asio.hpp>
#include <iostream>
#include <nlohmann/json.hpp>
#include "../../include/board/Board.hpp"
#include "../../include/ai/MasterAI.hpp"

using json = nlohmann::json;


int client(Board &board, std::atomic<uint8_t> &clientPlayer, std::atomic<uint8_t> &currentPlayer) {
    try {
        // 1. Verbindung zum Server
        asio::io_context io;
        asio::ip::tcp::socket socket(io);
        socket.connect(asio::ip::tcp::endpoint(
            asio::ip::address::from_string("127.0.0.1"), 5555));

        // 2. Spieler-ID empfangen
        char player_id[4];
        socket.read_some(asio::buffer(player_id));
        clientPlayer.store(std::stoi(player_id));
        std::cout << "Verbunden als Spieler " << static_cast<int>(clientPlayer.load()) << std::endl;

        // 3. "get"-Anfrage senden
        json get_request = "get";
        std::string get_request_str = get_request.dump() + "\n";
        socket.write_some(asio::buffer(get_request_str));
        // std::cout << "Sende initiale get-Anfrage" << std::endl;


        char server_msg[8192];

        while (true) {


            // 4. Server-Nachricht empfangen
            size_t bytes = socket.read_some(asio::buffer(server_msg));
            std::string msg_str(server_msg, bytes);
            json msg = json::parse(msg_str);
            // std::cout << "Empfangene Nachricht: " << msg.dump() << std::endl;
            if (msg["end"]) break;


            // 5. Nur handeln, wenn am Zug und wenn beide Spieler verbunden sind
            if (msg["bothConnected"] && ((msg["turn"] == "r" && clientPlayer.load() == 0) || (msg["turn"] == "b" && clientPlayer.load() == 1)) )
            {
                currentPlayer.store(clientPlayer.load()); // Set currentPlayer to clientPlayer before making a move

                // 6. FEN parsen (ohne " r"/" b" am Ende)
                std::string fen = msg["board"].get<std::string>();
                fen = fen.substr(0, fen.find(' '));  // Remove turn indicator

                board.parseFEN(fen);
                Board boardCopy = board; // Copy the board state for the AI
                // board.print();
                // auto start = std::chrono::high_resolution_clock::now();

                std::cout << "Suche startet." << std::endl;
                std::string bfen = board.toFEN();
                std::cout << "Aktuelle FEN: " << bfen << std::endl;
                SearchResult result = searchBestMove(boardCopy, !clientPlayer.load(), 2400, 0, true, true, true, true);
                std::cout << "Suche abgeschlossen. " << std::endl;

                // auto end = std::chrono::high_resolution_clock::now();
                // auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
                // if( duration.count() > 2400) {
                //     std::cout << "AI took too long: " << duration.count() << "ms" << std::endl;
                // }
                Move m = result.bestMove;
                board.doBoardChange(m, !clientPlayer.load());
                // 7. Zug im Server-Format senden
                // json response = {
                //     {"move",
                //      std::string(1, 'A' + m.from_col) + std::to_string(m.from_row + 1) + "-" +
                //      std::string(1, 'A' + m.to_col) + std::to_string(m.to_row + 1) + "-" +
                //      std::max(std::to_string(m.height), std::to_string(1))}
                // };
                std::string move_str = std::string(1, 'A' + m.from_col) + std::to_string(m.from_row + 1) + "-" +
                       std::string(1, 'A' + m.to_col) + std::to_string(m.to_row + 1) + "-" +
                       std::to_string(m.height);
                json response = move_str;

                std::string response_str = response.dump() + "\n";
                // std::cout << "Sende Zug: " << response_str  << std::endl;
                socket.write_some(asio::buffer(response_str));
                currentPlayer.store(!clientPlayer.load()); // Set currentPlayer to the opponent after making a move
            } else
            {
                socket.write_some(asio::buffer(get_request_str));
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        }
    } catch (std::exception& e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}