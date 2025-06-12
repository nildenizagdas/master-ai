#include "Board.hpp"
#include "MasterAI.hpp"
#include <iostream>
#include <nlohmann/json.hpp>
#include <boost/asio.hpp>
#include <chrono>
#include <thread>

namespace asio = boost::asio;
using json = nlohmann::json;
using namespace std::chrono_literals;

class GameClient {
public:
    GameClient() : socket_(io_context_) {}

    bool connect(const std::string& host, int port) {
        try {
            asio::ip::tcp::resolver resolver(io_context_);
            auto endpoints = resolver.resolve(host, std::to_string(port));
            asio::connect(socket_, endpoints);
            
            // Set timeout options
            socket_.set_option(asio::socket_base::receive_timeout(
                asio::chrono::seconds(5)));
            
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Connection error: " << e.what() << std::endl;
            return false;
        }
    }

    void run() {
        try {
            // Receive player ID
            int player = receivePlayerID();
            std::cout << "Connected as Player " << player << std::endl;

            Board board;
            while (true) {
                // Receive game state
                auto msg = receiveMessage();
                if (!msg.has_value()) {
                    std::cerr << "Failed to receive message" << std::endl;
                    break;
                }

                if (msg.value()["end"]) {
                    std::cout << "Game ended" << std::endl;
                    break;
                }

                // Update board
                if (!board.parseFEN(msg.value()["board"])) {
                    std::cerr << "FEN parsing failed" << std::endl;
                    continue;
                }

                // Make move if it's our turn
                if (isMyTurn(msg.value()["turn"], player)) {
                    makeMove(board, player);
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "Runtime error: " << e.what() << std::endl;
        }
    }

private:
    asio::io_context io_context_;
    asio::ip::tcp::socket socket_;

    int receivePlayerID() {
        char buffer[16];
        size_t bytes = socket_.read_some(asio::buffer(buffer));
        return std::stoi(std::string(buffer, bytes));
    }

    std::optional<json> receiveMessage() {
        try {
            asio::streambuf buffer;
            asio::read_until(socket_, buffer, '\n');
            
            std::istream is(&buffer);
            std::string message(std::istreambuf_iterator<char>(is), {});
            
            return json::parse(message);
        } catch (const std::exception& e) {
            std::cerr << "Receive error: " << e.what() << std::endl;
            return std::nullopt;
        }
    }

    bool isMyTurn(const std::string& turn, int player) {
        return (turn == "r" && player == 0) || (turn == "b" && player == 1);
    }

    void makeMove(Board& board, int player) {
        SearchResult result = searchBestMove(board, player, 2000);
        Move m = result.bestMove;

        json move_msg = {
            {"from", positionToString(m.from_row, m.from_col)},
            {"to", positionToString(m.to_row, m.to_col)},
            {"height", m.height}
        };

        sendMessage(move_msg.dump());
    }

    std::string positionToString(uint8_t row, uint8_t col) {
        return std::string(1, 'A' + col) + std::to_string(row + 1);
    }

    void sendMessage(const std::string& message) {
        try {
            std::string msg_with_newline = message + "\n";
            asio::write(socket_, asio::buffer(msg_with_newline));
        } catch (const std::exception& e) {
            std::cerr << "Send error: " << e.what() << std::endl;
        }
    }
};

int main() {
    GameClient client;
    if (client.connect("localhost", 5555)) {
        client.run();
    }
    return 0;
}