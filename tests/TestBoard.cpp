//
// Created by t_beh on 30.04.2025.
//

#include <Board.hpp>
#include <fstream>
#include <gtest/gtest.h>
#include <algorithm>
#include <string>



class BoardTest : public ::testing::Test {
protected:
    Board board;

    void SetUp() override {
        board.clearBoard();
        board.endgame();
    }
};

// test for getPossibleMoves
TEST_F(BoardTest, GetPossibleMovesReturnsValidMoves) {
    std::vector<Move> moves = board.getPossibleMoves(0);
    // board.print();
    ASSERT_FALSE(moves.empty()) << "Spieler 0 sollte Züge haben";

    // check if all moves are valid
    for (const auto& move : moves) {
        EXPECT_GE(move.from_row, 0) << "Ungültige from_row";
        EXPECT_LE(move.from_row, 6) << "Ungültige from_row";
        EXPECT_GE(move.from_col, 0) << "Ungültige from_col";
        EXPECT_LE(move.from_col, 6) << "Ungültige from_col";
        // move.print();
        EXPECT_TRUE(board.isPathClear(move.from_row, move.from_col, move.to_row, move.to_col))
            << "Pfad sollte frei sein";
    }
}

TEST_F(BoardTest, GetPossibleMovesTestFEN)
{
    board.parseFEN("3RG3/7/3r73/7/3b73/7/3BG3");
    board.print();
    std::vector<Move> expectedMoves = Board::parseMoves("D5-C5-1, D5-B5-2, D5-A5-3, D5-D6-1, D5-E5-1, D5-F5-2, D5-G5-3, D5-D4-1, D7-C7, D7-E7, D7-D6");
    std::vector<Move> moves = board.getPossibleMoves(1);
    std::sort(moves.begin(), moves.end());
    std::sort(expectedMoves.begin(), expectedMoves.end());

    for(Move move : moves) {
        std::cout << "Move: ";
        move.print();
    }

    ASSERT_EQ(moves.size(), expectedMoves.size()) << "Anzahl der Züge stimmt nicht überein";
    ASSERT_EQ(moves, expectedMoves) << "Züge stimmen nicht überein";

}


// main test case with unlimited FENs
TEST_F(BoardTest, TestMultipleFENs) {
    std::ifstream ifs("../testData/data.txt");
    ASSERT_TRUE(ifs.is_open()) << "Kann test_cases.txt nicht öffnen";

    std::string line;
    std::string fen;
    std::string moves_str;
    uint8_t player = 0;
    int test_case = 0;
    bool expect_fen = true;

    while (std::getline(ifs, line)) {
        if (line.empty()) continue;

        if (line == "---") {
            if (!fen.empty() && !moves_str.empty()) {
                // check test case
                SCOPED_TRACE("Testfall " + std::to_string(test_case) + ": FEN=" + fen);
                try {
                    board.parseFEN(fen);
                    std::vector<Move> expectedMoves = Board::parseMoves(moves_str);
                    std::vector<Move> moves = board.getPossibleMoves(player);

                    std::sort(moves.begin(), moves.end());
                    std::sort(expectedMoves.begin(), expectedMoves.end());

                    // debug output
                    // std::cout << "Testfall " << test_case << ":\n";
                    // std::cout << "FEN: " << fen << "\n";
                    // std::cout << "Board state:\n";
                    // board.print();
                    // std::cout << "Expected moves:\n";
                    // for (const auto& m : expectedMoves) {
                    //     m.print();
                    // }
                    // std::cout << "Actual moves:\n";
                    // for (const auto& m : moves) {
                    //     m.print();
                    // }



                    EXPECT_EQ(moves.size(), expectedMoves.size())
                        << "Anzahl der Züge stimmt nicht überein in Testfall " << test_case;
                    EXPECT_EQ(moves, expectedMoves)
                        << "Züge stimmen nicht überein in Testfall " << test_case;
                } catch (const std::exception& e) {
                    FAIL() << "Fehler in Testfall " << test_case << ": " << e.what();
                }
                ++test_case;
                fen.clear();
                moves_str.clear();
                expect_fen = true;
            }
            continue;
        }

        if (expect_fen && line.starts_with("FEN: ")) {
            fen = line.substr(5);
            expect_fen = false;
        } else if (!expect_fen && line.starts_with("Moves: ")) {
            moves_str = line.substr(7);
        } else if (line.starts_with("Player: "))
        {
            player = std::stoi(line.substr(8));
        }
        else {
            FAIL() << "Ungültiges Format in test_cases.txt, Zeile: " << line;
        }
    }

    // check last test case
    if (!fen.empty() && !moves_str.empty()) {
        SCOPED_TRACE("Testfall " + std::to_string(test_case) + ": FEN=" + fen);
        try {
            board.parseFEN(fen);
            std::vector<Move> expectedMoves = Board::parseMoves(moves_str);
            std::vector<Move> moves = board.getPossibleMoves(0);

            std::cout << "Testfall " << test_case << ":\n";
            std::cout << "FEN: " << fen << "\n";
            std::cout << "Board state:\n";
            board.print();
            std::cout << "Expected moves:\n";
            for (const auto& m : expectedMoves) {
                m.print();
            }
            std::cout << "Actual moves:\n";
            for (const auto& m : moves) {
                m.print();
            }

            std::sort(moves.begin(), moves.end());
            std::sort(expectedMoves.begin(), expectedMoves.end());

            EXPECT_EQ(moves.size(), expectedMoves.size())
                << "Anzahl der Züge stimmt nicht überein in Testfall " << test_case;
            EXPECT_EQ(moves, expectedMoves)
                << "Züge stimmen nicht überein in Testfall " << test_case;
        } catch (const std::exception& e) {
            FAIL() << "Fehler in Testfall " << test_case << ": " << e.what();
        }
    }
    std::cout << test_case <<" Testcases durchlaufen.\n";
    ifs.close();
}