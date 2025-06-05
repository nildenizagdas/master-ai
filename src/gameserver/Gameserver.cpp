// GameServer.cpp
#include "Board.hpp"
#include "MasterAI.hpp"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>
#include <random>


extern const char columns[7]; 


class GameServer 
{
private:
    struct GameSession 
    {
        Board board;
        uint8_t currentPlayer; // 0 or 1
        std::string player0Id;
        std::string player1Id;
        bool gameOver;
        uint8_t winner; // 0, 1, or 2 (none)
    };

    std::map<std::string, GameSession> games;
    std::mutex gamesMutex;
    std::random_device rd;
    std::mt19937 gen;

public:
    GameServer() : gen(rd()) {}

    // Create a new game session and return game ID
    std::string createGame(const std::string& playerId, bool useAI = false) 
    {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        // Generate unique game ID
        std::uniform_int_distribution<> dis(1000, 9999);
        std::string gameId = "G" + std::to_string(dis(gen));
        
        while (games.find(gameId) != games.end()) 
        {
            gameId = "G" + std::to_string(dis(gen));
        }

        // Initialize game session
        GameSession session;
        session.board = Board();
        session.currentPlayer = 0;
        session.player0Id = playerId;
        session.player1Id = useAI ? "AI" : "";
        session.gameOver = false;
        session.winner = 2;

        games[gameId] = session;
        return gameId;

        
    }

    // Join an existing game
    bool joinGame(const std::string& gameId, const std::string& playerId) 
    {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        auto it = games.find(gameId);
        if (it == games.end()) 
        {
            return false;
        }

        if (!it->second.player1Id.empty()) 
        {
            return false; // Game already has two players
        }

        it->second.player1Id = playerId;
        return true;
    }

    // Get current game state as FEN string
    std::string getGameState(const std::string& gameId) 
    {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        auto it = games.find(gameId);
        if (it == games.end()) 
        {
            return "";
        }

        // Convert board to FEN (need to implement this in Board.cpp)
        // return it->second.board.toFEN();
        return "FEN representation not implemented yet";
    }

    // Make a move in the game
    bool makeMove(const std::string& gameId, const std::string& playerId, const std::string& moveStr) {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        auto it = games.find(gameId);
        if (it == games.end()) 
        {
            return false;
        }

        GameSession& session = it->second;
        if (session.gameOver) 
        {
            return false;
        }

        // Check if it's the player's turn
        if ((session.currentPlayer == 0 && playerId != session.player0Id) ||
            (session.currentPlayer == 1 && playerId != session.player1Id)) 
            {
            return false;
        }

        try {
            // Parse the move
            std::vector<Move> moves = session.board.parseMoves(moveStr);
            if (moves.empty()) 
            {
                return false;
            }

            // Validate the move --> Possible Moves?
            std::vector<Move> possibleMoves = session.board.getPossibleMoves(session.currentPlayer);
            bool valid = false;
            for (const auto& pm : possibleMoves) 
            {
                if (pm.from_row == moves[0].from_row && pm.from_col == moves[0].from_col &&
                    pm.to_row == moves[0].to_row && pm.to_col == moves[0].to_col &&
                    pm.height == moves[0].height) 
                    {
                    valid = true;
                    break;
                }
            }

            if (!valid) 
            {
                return false;
            }

            // Execute the move
            session.board.doMove(moves[0], session.currentPlayer);

            // Check for game over
            uint8_t gameState = session.board.isGameOver();
            if (gameState != 2) 
            {
                session.gameOver = true;
                session.winner = gameState;
            }

            // Switch player
            session.currentPlayer = !session.currentPlayer;

            // If next player is AI, make AI move
            if (!session.gameOver && ((session.currentPlayer == 0 && session.player0Id == "AI") ||
                                     (session.currentPlayer == 1 && session.player1Id == "AI")))
            {
                makeAIMove(gameId);
            }

            return true;
        } 
        catch (...) 
        {
            return false;
        }
    }

    // Make AI move (internal use)
    void makeAIMove(const std::string& gameId) 
    {
        auto it = games.find(gameId);
        if (it == games.end()) 
        {
            return;
        }

        GameSession& session = it->second;
        
        // Use negamax to find best move
        NegamaxResult result = startNegamax(session.board, session.currentPlayer, 3);
        
        // Execute the move
        session.board.doMove(result.bestMove, session.currentPlayer);

        // Check for game over
        uint8_t gameState = session.board.isGameOver();
        if (gameState != 2) 
        {
            session.gameOver = true;
            session.winner = gameState;
        }

        // Switch player
        session.currentPlayer = !session.currentPlayer;
    }

    // Get game status
    std::string getGameState(const std::string& gameId) 
    {
        std::lock_guard<std::mutex> lock(gamesMutex);
        auto it = games.find(gameId);
        if (it == games.end()) return "";
        return it->second.board.toFEN() + " " + (it->second.currentPlayer == 0 ? "b" : "r");
    }

    std::vector<std::string> getPossibleMoves(const std::string& gameId) 
    {
        std::lock_guard<std::mutex> lock(gamesMutex);
        auto it = games.find(gameId);
        if (it == games.end()) 
        return {};

        const auto& moves = it->second.board.getPossibleMoves(it->second.currentPlayer);
        std::vector<std::string> moveStrings;
        for (const auto& move : moves) 
        {
            moveStrings.push_back(
                std::string(1, columns[move.from_col]) + std::to_string(move.from_row + 1) + "-" +
                std::string(1, columns[move.to_col]) + std::to_string(move.to_row + 1) +
                (move.height > 0 ? "-" + std::to_string(move.height) : "")
            );
        }
        return moveStrings;
    }
};