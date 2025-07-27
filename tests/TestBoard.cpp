//
// Created by t_beh on 30.04.2025.
//

#include <fstream>
#include <gtest/gtest.h>
#include <algorithm>
#include <stack>
#include <string>

#include "board/Board.hpp"


class TestBoard : public ::testing::Test {
protected:
    Board board;

};

TEST_F(TestBoard, IsGameOverStartingPosition) {
    board.startgame();
    Board board2 = board;
    EXPECT_EQ(board.isGameOver(), 2) << "Spiel sollte noch nicht vorbei sein";
    EXPECT_EQ(board, board2) << "Startposition sollte gleich sein";
}

// test for getPossibleMoves
TEST_F(TestBoard, GetPossibleMovesReturnsValidMoves) {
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
        // EXPECT_TRUE(board.isPathClear(move.from_row, move.from_col, move.to_row, move.to_col))
        //     << "Pfad sollte frei sein";
    }
}

TEST_F(TestBoard, GetPossibleMovesTestFEN)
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
TEST_F(TestBoard, TestMultipleFENs) {
    std::ifstream ifs("../../testData/dataBoard.txt");
    ASSERT_TRUE(ifs.is_open()) << "Kann dataBoard.txt nicht öffnen";

    std::string line;
    std::string fen;
    std::string moves_str;
    uint8_t player = 0;
    int test_case = 0;
    bool expect_fen = true;

    while (std::getline(ifs, line)) {
        if (line.empty()) break;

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


    std::cout << test_case <<" Testcases durchlaufen.\n";
    ifs.close();
}

TEST_F(TestBoard, TestMakeBoardChange) {
    board.startgame();
    // board.print();
    Move move = {6, 3, 5, 3, 1}; // Example: move from D7 to D6, height 1
    BoardChange change = board.doBoardChange(move, 1);
    // board.print();

    // Check that the move is recorded correctly
    EXPECT_EQ(change.move, move);
    EXPECT_FALSE(change.capturedGuard);
    EXPECT_FALSE(change.capturedTower);
    EXPECT_EQ(change.player, 1);

    ////////////////

    board.clearBoard();
    board.setGuard(4, 4, 1); // Place guard at E5 for player 1
    board.setTower(5, 4, 1, 0); // Place tower at E6 for player 0
    // board.print();
    move = {5, 4, 4, 4, 1}; // Move tower from E6 to E5, capturing guard
    change = board.doBoardChange(move, 0);
    // board.print();

    EXPECT_TRUE(change.capturedGuard);
    EXPECT_FALSE(change.capturedTower);
    EXPECT_EQ(change.move, move);

    ///////////////

    board.clearBoard();
    board.setTower(4, 4, 1, 1); // Place tower at E5 for player 1
    board.setTower(5, 4, 2, 0); // Place tower at E6 for player 0
    // board.print();
    move = {5, 4, 4, 4, 1}; // Move tower from E6 to E5, capturing tower
    change = board.doBoardChange(move, 0);
    // board.print();

    EXPECT_FALSE(change.capturedGuard);
    EXPECT_TRUE(change.capturedTower);
    EXPECT_EQ(change.captured_height, 1);
    EXPECT_EQ(change.move, move);

    /////////////////

    board.clearBoard();
    board.setGuard(4, 4, 1); // Place guard at E5 for player 1
    board.setTower(5, 4, 5, 0); // Place tower at E6 for player 0
    // board.print();
    move = {4, 4, 5, 4, 0}; // Move guard from E5 to E6, capturing tower
    change = board.doBoardChange(move, 1);
    // board.print();

    EXPECT_FALSE(change.capturedGuard);
    EXPECT_TRUE(change.capturedTower);
    EXPECT_EQ(change.captured_height, 5);
    EXPECT_EQ(change.move, move);
}

TEST_F(TestBoard, UndoBoardChangeSimpleMove) {
    board.startgame();
    Board original = board; // Copy for comparison
    // board.print();
    Move move = {6, 3, 5, 3, 0};
    // move.print();
    BoardChange change = board.doBoardChange(move, 1);
    board.print();
    board.undoBoardChange(change);
    board.print();


    EXPECT_EQ(board, original) << "Board should be restored after undoing simple move";
}

TEST_F(TestBoard, UndoBoardChangeCaptureGuard) {
    board.clearBoard();
    board.setGuard(4, 4, 1);
    board.setTower(5, 4, 1, 0);
    Board original = board;

    Move move = {5, 4, 4, 4, 1};
    BoardChange change = board.doBoardChange(move, 0);
    board.undoBoardChange(change);

    EXPECT_EQ(board, original) << "Board should be restored after undoing guard capture";
}

TEST_F(TestBoard, UndoBoardChangeCaptureTower) {
    board.clearBoard();
    board.setTower(4, 4, 1, 1);
    board.setTower(5, 4, 2, 0);
    Board original = board;

    Move move = {5, 4, 4, 4, 1};
    BoardChange change = board.doBoardChange(move, 0);
    board.undoBoardChange(change);

    EXPECT_EQ(board, original) << "Board should be restored after undoing tower capture";
}

TEST_F(TestBoard, UndoBoardChangeGuardCapturesTower) {
    board.clearBoard();
    board.setGuard(4, 4, 1);
    board.setTower(5, 4, 5, 0);
    Board original = board;

    Move move = {4, 4, 5, 4, 0};
    BoardChange change = board.doBoardChange(move, 1);
    board.undoBoardChange(change);

    EXPECT_EQ(board, original) << "Board should be restored after undoing guard capturing tower";
}

// main test case for make- and undoBoardChange logic
TEST_F(TestBoard, UndoBoardChangeRandomMoves) {
    board.startgame();
    Board original = board; // Copy for comparison
    uint8_t player = 0;
    std::stack<BoardChange> changes;
    int j = 0;

    // Generate random moves and apply them
    for (int i = 0; i < 10; i++) {

        while (board.isGameOver() == 2) {

            Move randomMove = board.randomNextMove(player);
            BoardChange change = board.doBoardChange(randomMove, player);
            changes.push(change);
            player = !player;
            j++;
        }
        std::cout << "Board after " << j + 1 << " iterations.\n";
        board.print();

        while (!changes.empty()) {
            board.undoBoardChange(changes.top());
            changes.pop();
        }
        j = 0;

        EXPECT_EQ(board, original) << "Board should be restored after random moves";
        std::cout << "Board after restoring: \n";
        board.print();
        std::cout << "Original Board: \n";
        original.print();

    }



}

TEST_F(TestBoard, EvaluateStartingPosition) {
    board.startgame();
    const auto moves = board.getPossibleMoves(0);
    const int32_t score = board.evaluate(0,moves);
    EXPECT_EQ(score, 0) << "Score should be 0 in starting position";
}

TEST_F(TestBoard, EvaluateMidgamePosition) {
    board.midgame();
    board.print();
    auto moves = board.getPossibleMoves(0);
    auto moves1 = board.getPossibleMoves(1);
    const int32_t score = board.evaluate(0, moves);
    EXPECT_NE(score, 0) << "Score should not be 0 in midgame position";
    EXPECT_TRUE(score > board.evaluate(1,moves1))
        << "Player 0 should have a higher score than Player 1 in midgame position";
}

TEST_F(TestBoard, InitializeHashConsistency) {
    board.startgame();
    Board board1;

    board1.initializeHash(0);

    for(int i = 0; i < 10; i++) {
        board.initializeHash(0);
        EXPECT_EQ(board.getHash(), board1.getHash()) << "Hashes should be equal after initialization";

    }

}

TEST_F(TestBoard, IncrementHashSimpleMove) {
    for (int i = 0; i < 100; i++) {
        board.startgame();
        Board board1;
        board.initializeHash(1);
        uint64_t oldHash = board.getHash();
        Move move = board.randomNextMove(1);

        BoardChange change = board.doBoardChange(move, 1);
        board1.doMove(move, 1);

        board1.initializeHash(0);

        EXPECT_EQ(board, board1) << "Ungleiche Boards";
        EXPECT_EQ(board.getHash(), board1.getHash()) << "Hash nach inkrementellem Update stimmt nicht mit Neuberechnung überein";
        board.print();

        board.undoBoardChange(change);

        EXPECT_EQ(board.getHash(), oldHash) << "Hash nach Undo stimmt nicht mit Ursprungswert überein";
    }
}

TEST_F(TestBoard, IncrementHashCaptureGuard) {
    Board board1;
    board1.clearBoard();
    board.clearBoard();

    board1.setGuard(4, 4, 1);
    board1.setTower(5, 4, 1, 0);
    board.setGuard(4, 4, 1);
    board.setTower(5, 4, 1, 0);
    board.initializeHash(0);
    const uint64_t oldHash = board.getHash();

    const Move move = {5, 4, 4, 4, 1};
    BoardChange change = board.doBoardChange(move, 0);
    board1.doMove(move, 0);
    board1.initializeHash(1);
    board.print();

    EXPECT_EQ(board.getHash(), board1.getHash()) << "Hash nach Guard-Capture inkrementell falsch";

    board.undoBoardChange(change);
    board.print();

    EXPECT_EQ(board.getHash(), oldHash) << "Hash nach Undo Guard-Capture inkrementell falsch";
}

TEST_F(TestBoard, IncrementHashCaptureTower) {
    Board board1;
    board1.clearBoard();
    board.clearBoard();

    board.setTower(4, 4, 1, 1);
    board.setTower(5, 4, 2, 0);
    board1.setTower(4, 4, 1, 1);
    board1.setTower(5, 4, 2, 0);

    board.initializeHash(0);

    const uint64_t oldHash = board.getHash();

    const Move move = {5, 4, 4, 4, 1};
    BoardChange change = board.doBoardChange(move, 0);
    board1.doMove(move, 0);
    board1.initializeHash(1);

    EXPECT_EQ(board.getHash(), board1.getHash()) << "Hash nach Tower-Capture inkrementell falsch";

    board.undoBoardChange(change);
    EXPECT_EQ(board.getHash(), oldHash) << "Hash nach Undo Tower-Capture inkrementell falsch";
}

TEST_F(TestBoard, IncrementHashRandomMoves) {
    board.startgame();
    Board original = board; // Copy for comparison
    uint8_t player = 0;
    std::stack<BoardChange> changes;
    int j = 0;
    board.initializeHash(player);
    const uint64_t oldHash = board.getHash();


    // Generate random moves and apply them
    for (int i = 0; i < 10; i++) {

        while (board.isGameOver() == 2) {

            Move randomMove = board.randomNextMove(player);
            BoardChange change = board.doBoardChange(randomMove, player);
            changes.push(change);
            player = !player;
            j++;
        }
        std::cout << "Board after " << j + 1 << " iterations.\n";
        board.print();

        while (!changes.empty()) {
            board.undoBoardChange(changes.top());
            changes.pop();
        }
        j = 0;

        EXPECT_EQ(board, original) << "Board should be restored after random moves";
        EXPECT_EQ(board.getHash(), oldHash) << "Hash should be restored after random moves";

    }
}