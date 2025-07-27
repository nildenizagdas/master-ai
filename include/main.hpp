//
// Created by t_beh on 30.04.2025.
//

#ifndef MAIN_HPP
#define MAIN_HPP
#include <stack>

int main();
void benchmarkRandom();
void AIvsAIRandom();
void AIvsAI(Board& board, uint8_t& currentPlayer, std::stack<BoardChange>& changes, std::chrono::time_point<std::chrono::high_resolution_clock>& startTime, std::chrono::milliseconds time, std::chrono::milliseconds moveDelay);
void negamaxVsAlphabeta();
void alphaBetaCompareFeatures();
void benchmarkEvaluate();

#endif //MAIN_HPP

