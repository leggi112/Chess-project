#pragma once

#include "game_logic.hpp"
#include "move_validation.hpp"
#include <vector>

/**
 * @file network_protocoll.hpp
 *
 * @brief Transform gamestates and moves into network protocoll vector
 */

std::vector<uint8_t> exportTCP(Move move, GameState state);
