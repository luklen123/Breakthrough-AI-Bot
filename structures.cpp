#include "bits/stdc++.h"

struct Move {
    uint8_t from = 255;
    uint8_t to = 255;
};

struct GameState {
    uint64_t pieces[2];
    bool turn;          // 0 - white, 1 - black
};

struct SearchResult {
    Move best_move;
    int score;          // evaluation from the AI player's perspective
    uint64_t nodes;     // nodes visited during this search
};



