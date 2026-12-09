#include <iostream>
#include <string>
using namespace std;

int main(){
    cout << "1 1\n";

    int width, height, player_id;
    cin >> width >> height >> player_id;

    

    // skipping first move for judge 
    char temp;
    if(player_id == 0) for(int i=0; i<width * height; i++) cin >> temp;


}

