#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <vector>

using namespace std;

vector<bool> input_to_row(string s){
    vector<bool> result;
    for (char c : s){
        switch(c){
        case ('#'):
            result.push_back(1);
            break;
        case ('.'):
            result.push_back(0);
            break;
        default:
            break;
        }
    }
    return result;
}

void make_bit_map(int row, int col, int row_max, int col_max){
    vector<vector<bool>> bit_map(row_max, vector<bool>(col_max, false));

    int max_jumps = min(row_max,col_max) == row_max ? row_max : col_max;
    max_jumps -= max(row,col) == row ? row : col; 
    cout << "max_jumps " << max_jumps << endl;

    bit_map[row][col] = 1;
    
    for(int jumps_away = 1; jumps_away < max_jumps; jumps_away++){
        bit_map[row+jumps_away][col + jumps_away] = 1;
        bit_map[row+jumps_away][col] = 1;
        bit_map[row][col+jumps_away] = 1;
    }

    for(int i = 0; i < row_max; i++){
        for(int j = 0; j < col_max; j++){
            cout << bit_map[i][j];
        }
        cout << endl;
    }

    cout << endl;

}

int find_next(vector<bool> v, int start, int max){
    int distance = 1;
    for(int i = start; i < max; i++){
        if(v[i]) return distance;
        distance++;
    }
    return -1;
}

int main(){
    ifstream in;
    in.open("file.txt");
    if(in.fail()) exit(0);

    string input;
    vector<vector<bool>> input_map;
    int answer = 0; 

    while(getline(in, input)){
        input_map.push_back(input_to_row(input));
    }
    in.close();

    for(auto v : input_map){
        for(auto b : v){
            cout << b;
        }
        cout << endl;
    }

    cout << endl;

    int row_max = input_map.size();
    int col_max = input_map[0].size();

    int row = 0;
    int col = 0;
    for(vector<bool> v : input_map){
        for(bool b : v){
            if (b){
                cout << row << "," << col << endl;
                int start = col + 1;
                int jump = 0;

                while(start < col_max){
                    cout << "start " << start << endl;
                    int placeholder = find_next(v, start, col_max);
                    if(placeholder == -1) break;
                    jump += placeholder;
                    cout << "jump " << jump << endl;
                    if((row + jump < row_max) &&
                       (input_map[row + jump][col]) && 
                       (input_map[row + jump][col + jump])) {
                        answer++;
                        cout << row << "," << col + jump << " ";
                        cout << row + jump << "," << col << " ";
                        cout << row + jump << "," << col + jump << " ";
                        cout << endl;
                    }
                    start = col + 1 + jump;
                }
            }
            cout << endl;
            col++;
        }
        col = 0;
        row++;
    }

    cout << answer << endl;
}