#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "functions.cpp"
using namespace std;

constexpr int CHECK_MAX_DEPTH = 5;     // correctness check: minimax vs alpha-beta
constexpr int MINIMAX_MAX_DEPTH = 5;   
constexpr int ALPHABETA_MAX_DEPTH = 7;
constexpr int REPEATS = 5;

struct BenchPosition{
    GameState state;
    int ply;
};

vector<BenchPosition> load_positions(const string& path){
    vector<BenchPosition> positions;

    ifstream file(path);
    if(!file){
        cerr << "Cannot open path: " << path << "\n";
        return positions;
    }

    uint64_t pieces_a, pieces_b;
    int turn, ply;
    while(file >> pieces_a >> pieces_b >> turn >> ply){
        BenchPosition pos;
        pos.state.pieces[0] = pieces_a;
        pos.state.pieces[1] = pieces_b;
        pos.state.turn = turn;
        pos.ply = ply;
        positions.push_back(pos);
    }

    return positions;
}

// Runs the search REPEATS times and returns the median time in milliseconds.
double median_time_ms(const GameState& state, bool use_alpha_beta, uint64_t& nodes){
    vector<double> times;
    for(int r = 0; r < REPEATS; r++){
        auto start = chrono::steady_clock::now();
        SearchResult result = check_moves(state, state.turn, use_alpha_beta);
        chrono::duration<double, milli> elapsed = chrono::steady_clock::now() - start;
        times.push_back(elapsed.count());
        nodes = result.nodes;
    }
    sort(times.begin(), times.end());
    return times[REPEATS / 2];
}

int main(){
    vector<BenchPosition> positions = load_positions("positions.txt");
    if(positions.empty()){
        cerr << "No positions to benchmark.\n";
        return 1;
    }

    // 1. Correctness: both algorithms must agree on the best score.
    for(size_t p = 0; p < positions.size(); p++){
        for(int d = 1; d <= CHECK_MAX_DEPTH; d++){
            max_depth = d;
            const GameState& state = positions[p].state;
            int alpha_beta = check_moves(state, state.turn, true).score;
            int minimax_score = check_moves(state, state.turn, false).score;
            if(alpha_beta != minimax_score){
                cerr << "Mismatch at position " << p << ", depth " << d << ": alpha-beta "
                     << alpha_beta << ", minimax " << minimax_score << "\n";
                return 1;
            }
        }
        cerr << "checked position " << p + 1 << "/" << positions.size() << "\n";
    }

    // 2. Measurement, written as CSV to stdout.
    cout << "pos_id,ply,algo,depth,nodes,time_ms\n";
    for(size_t p = 0; p < positions.size(); p++){
        const BenchPosition& pos = positions[p];
        for(int d = 1; d <= ALPHABETA_MAX_DEPTH; d++){
            max_depth = d;
            uint64_t nodes = 0;
            double ms = median_time_ms(pos.state, true, nodes);
            cout << p << "," << pos.ply << ",alphabeta," << d << "," << nodes << "," << ms << "\n";

            if(d <= MINIMAX_MAX_DEPTH){
                ms = median_time_ms(pos.state, false, nodes);
                cout << p << "," << pos.ply << ",minimax," << d << "," << nodes << "," << ms << "\n";
            }
        }
        cerr << "measured position " << p + 1 << "/" << positions.size() << "\n";
    }
    return 0;
}