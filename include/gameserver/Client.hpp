//
// Created by t_beh on 13.06.2025.
//

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <atomic>

int client(Board &board, std::atomic<uint8_t> &clientPlayer, std::atomic<uint8_t> &currentPlayer);

#endif //CLIENT_HPP
