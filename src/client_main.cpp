#include "Board.hpp"
#include "MasterAI.hpp"
#include <iostream>
#include <nlohmann/json.hpp>
#include <boost/asio.hpp>

namespace asio = boost::asio;
using json = nlohmann::json;

int main() {
    try {
        // 1. Verbindung zum Server
        asio::io_context io;
        asio::ip::tcp::socket socket(io);
        socket.connect(asio::ip::tcp::endpoint(
            asio::ip::address::from_string("localhost"), 5555));

        // 2. Spieler-ID empfangen
        char player_id[4];
        socket.read_some(asio::buffer(player_id));
        int player = std::stoi(player_id);
        std::cout << "Verbunden als Spieler " << player << std::endl;

        Board board;
        char server_msg[8192];

        while (true) {
            // 3. Server-Nachricht empfangen
            size_t bytes = socket.read_some(asio::buffer(server_msg));
            std::string msg_str(server_msg, bytes);
            json msg = json::parse(msg_str);

            if (msg["end"]) break;

            // 4. FEN parsen (ohne " r"/" b" am Ende)
            std::string fen = msg["board"].get<std::string>();
            fen = fen.substr(0, fen.find(' '));  // Remove turn indicator
            
            if (!board.parseFEN(fen)) {
                std::cerr << "FEN-Parsing fehlgeschlagen: " << fen << std::endl;
                continue;
            }

            // 5. Nur handeln, wenn am Zug
            if ((msg["turn"] == "r" && player == 0) || 
                (msg["turn"] == "b" && player == 1)) {
                
                SearchResult result = searchBestMove(board, player, 2000);
                Move m = result.bestMove;

                // 6. Zug im Server-Format senden
                json response = {
                    {"move", 
                     std::string(1, 'A' + m.from_col) + std::to_string(m.from_row + 1) + "-" +
                     std::string(1, 'A' + m.to_col) + std::to_string(m.to_row + 1) + "-" +
                     std::to_string(m.height)}
                };
                std::string response_str = response.dump() + "\n";
                socket.write_some(asio::buffer(response_str));
            }
        }
    } catch (std::exception& e) {
        std::cerr << "FEHLER: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}