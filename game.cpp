#include <iostream>
#include <string>
#include "functions.cpp"
using namespace std;

void start_interactive_mode(){
    cout << "-----------------------------------\n";
    cout << "Hi, welcome in Breakthrough game!\n";
    cout << "-----------------------------------\n\n";
    cout << "Choose Your side!\nEnter W (for whites), B (for blacks), N (for none, game between bots): ";

    char player_side;
    cin >> player_side;

    switch (player_side){
        case 'W':
            game(1);
            break;
        case 'B':
            game(0);
            break;
        case 'N':
            game(2);
            break;
        default:
            cout << "Entered invalid value :(";
    }    
}


void start_bot_mode(int ai_player){
    GameState state = init_board();

    while(!is_game_over(state)){
        if(state.turn == ai_player){
            // this program turn
            Move selected_move = get_best_move(state, ai_player);

            cout << encode(selected_move.from) << " " << encode(selected_move.to) << "\n";
            cout.flush();

            state = make_move(state, selected_move);
        } else {
            // oponent's program turn
            string idx_from, idx_to;
            if(!(cin >> idx_from >> idx_to)) break;

            Move enemy_move;
            enemy_move.from = decode(idx_from);
            enemy_move.to = decode(idx_to);

            state = make_move(state, enemy_move);
        }
    }
}


void contest_bot_mode(){

    // printing game mode
    cout << "1 1" << endl;

    // taking game details
    int width, height, player_id;
    if(!(cin >> width >> height >> player_id)) return;
    const int ai_player = player_id;

    GameState state = init_board();

    if(player_id == 0){
        string field_char;
        for(int i=0; i<width * height; i++){
            cin >> field_char;
        }
    }

    while(!is_game_over(state)){
        if(state.turn == ai_player){
            // ME
            Move selected_move = get_best_move(state, ai_player);
            pair<int,int> from = contest_encode(selected_move.from);
            pair<int,int> to = contest_encode(selected_move.to);

            cout << from.first << " " << from.second << " " << to.first << " " << to.second << endl;

            state = make_move(state, selected_move);
        } else {
            // OPPONENT
            pair<int,int> from, to;
            if(!(cin >> from.first >> from.second >> to.first >> to.second)) break;

            Move enemy_move;
            enemy_move.from = contest_decode(from);
            enemy_move.to = contest_decode(to);

            state = make_move(state, enemy_move);
        }
    }
}


