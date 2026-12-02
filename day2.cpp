#include <iostream>
#include <fstream>
#include <stdlib.h>

using namespace std;

int main(){
    ifstream in;
    in.open("file.txt");
    if(in.fail()) exit(0);

    string input;

    while(getline(in, input)){
        cout << input << endl;
    }

    in.close();
}