#include <iostream>
#include <fstream>
#include <stdlib.h>

using namespace std;

class node{
    private:
    char c;
    node * before;
    node * after;

    public:
    node(char c_, node * before_, node * after_) {c = c_; before = before_; after = after_;}
    node(char c_) {c = c_;}
    char get_c(){return c;}
    node * get_before(){return before;}
    node * get_after(){return after;}
    void set_before(node * b){before = b;}
    void set_after(node * a){after = a;}
    void set_nodes(node * before_, node * after_){before = before_; after = after_;}
};

class circular_list{
    private:
    node * pos;

    public:
    circular_list(node * pos_){pos = pos_;}
    void set_pos(node * pos_){pos = pos_;}
    int find(char c);
};

int circular_list::find(char c){
    if(pos->get_c() == c) return 6;
    int result = 0;
    do{
        result++;
        set_pos(pos->get_after());
    }while(pos->get_c() != c);
    return result;
}

int main(){
    node r = node('r');
    node o = node('o');
    node y = node('y');
    node g = node('g');
    node b = node('b');
    node v = node('v');

    r.set_nodes(&v, &o); 
    o.set_nodes(&r, &y); 
    y.set_nodes(&o, &g); 
    g.set_nodes(&y, &b); 
    b.set_nodes(&g, &v); 
    v.set_nodes(&b, &r); 
    
    circular_list l = circular_list(&r);

    ifstream in;
    in.open("file.txt");
    if(in.fail()) exit(0);

    char input;

    int answer = 0; 

    while(in.get(input)){

        answer += l.find(input);

        // cout << input << " " << l.find(input) << endl;

    }

    in.close();

    cout << answer << endl;
}