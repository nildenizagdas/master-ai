//
// Created by t_beh on 18.05.2025.
//

#include <fstream>
#include <gtest/gtest.h>

#include "ai/MasterAI.hpp"

class TestMasterAI : public ::testing::Test {
protected:
    Board board;

};

TEST_F(TestMasterAI, TestNegamax) {
    std::ifstream ifs("../../testData/dataNegamax.txt");
    ASSERT_TRUE(ifs.is_open()) << "Kann dataNegamax.txt nicht öffnen";

    std::string line;
    std::string fen;
    std::string moves_str;
    int player = 0;
    int d1 = 0;
    int d2 = 0;
    int d3 = 0;
    int d4 = 0;
    int d5 = 0;
    int test_case = 1;
    bool expect_fen = true;

    while (std::getline(ifs, line)) {
        if (line.empty()) {
            break;
        }

        if (line == "---") {
            if (!fen.empty() && !moves_str.empty()) {
                SCOPED_TRACE("Testfall " + std::to_string(test_case) + ": FEN=" + fen);
                try {
                    board.parseFEN(fen);
                    board.print();
                    std::vector<Move> expectedBestMove = Board::parseMoves(moves_str);
                    SearchResult result = searchBestMove(board, player, 2000000, 1, false, false, false, false, 5);
                    Move bestMove = result.bestMove;
                    bestMove.print();
                    std::cout <<"Score: " << result.score << std::endl;


                    ASSERT_EQ(result.complete, true)
                        << "Suchvorgang wurde nicht vollständig abgeschlossen in Testfall " << test_case;

                    EXPECT_EQ(bestMove, expectedBestMove[0])
                        << "Züge stimmen nicht überein in Testfall " << test_case;

                    EXPECT_EQ(bestMove, expectedBestMove[0])
                        << "Züge stimmen nicht überein in Testfall " << test_case;

                    EXPECT_EQ(d1, result.nodesPerDepth[1])
                        << "Anzahl der Züge in Tiefe 1 stimmt nicht überein in Testfall " << test_case;
                    EXPECT_EQ(d2, result.nodesPerDepth[2])
                        << "Anzahl der Züge in Tiefe 2 stimmt nicht überein in Testfall " << test_case;
                    EXPECT_EQ(d3, result.nodesPerDepth[3])
                        << "Anzahl der Züge in Tiefe 3 stimmt nicht überein in Testfall " << test_case;
                    EXPECT_EQ(d4, result.nodesPerDepth[4])
                        << "Anzahl der Züge in Tiefe 4 stimmt nicht überein in Testfall " << test_case;
                    EXPECT_EQ(d5, result.nodesPerDepth[5])
                        << "Anzahl der Züge in Tiefe 5 stimmt nicht überein in Testfall " << test_case;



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
        } else if (!expect_fen && line.starts_with("BestMove: ")) {
            moves_str = line.substr(10);
        } else if (line.starts_with("Player: ")) {
            player = std::stoi(line.substr(8));
        } else if(line.starts_with("D1: ")) {
            d1 = std::stoi(line.substr(4));
        } else if(line.starts_with("D2: ")) {
            d2 = std::stoi(line.substr(4));
        } else if(line.starts_with("D3: ")) {
            d3 = std::stoi(line.substr(4));
        } else if(line.starts_with("D4: ")) {
            d4 = std::stoi(line.substr(4));
        } else if(line.starts_with("D5: ")) {
            d5 = std::stoi(line.substr(4));
        } else {
            FAIL() << "Ungültiges Format in dataMinimax.txt, Zeile: " << line;
        }
    }

    std::cout << test_case <<" Testcases durchlaufen.\n";
    ifs.close();
}