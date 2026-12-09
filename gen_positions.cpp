#include "functions.cpp"

int main(){
    mt19937 rng(42);                       
    ofstream out("positions.txt");
    max_depth = 3;                         

    GameState start = init_board();
    out << start.pieces[0] << " " << start.pieces[1] << " " << start.turn << " 0\n";
    int saved = 1;

    while(saved < 30){
        GameState state = init_board();
        for(int ply = 1; ply <= 30 && !is_game_over(state); ply++){
            vector<Move> moves = generate_possible_moves(state);

            Move m;
            bool random_move = ply <= 4 || uniform_real_distribution<double>(0, 1)(rng) < 0.2;
            if(random_move) m = moves[uniform_int_distribution<size_t>(0, moves.size() - 1)(rng)];
            else            m = check_moves(state, state.turn, true).best_move;

            state = make_move(state, m);

            if(ply % 10 == 0 && !is_game_over(state) && saved < 30){
                out << state.pieces[0] << " " << state.pieces[1] << " " << state.turn << " " << ply << "\n";
                saved++;
            }
        }
    }
}