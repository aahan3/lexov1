#include <iostream>
#include <vector>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <memory>

using namespace std;

const uint64_t row = 0b1111111100000000000000000000000000000000000000000000000000000000;
const uint64_t col = 0b1000000010000000100000001000000010000000100000001000000010000000;

bool valid_pawn_move(uint64_t pawns_white, uint64_t pawns_black,uint64_t all_white, uint64_t all_black, uint64_t from, uint64_t to) {
    if((from&pawns_white) != 0){
        if((to << 8) == from && ((to & all_black) == 0) ) return true;
        else if ((to & all_black) != 0 &&(((from & col) == 0 && (to << 7) == from)||((from & (col >> 7)) == 0 && (to << 9) == from)))return true;
        else if((from & (row >> 8)) != 0 && ((to << 16)&from) != 0 && ((to & (all_black|all_white)) == 0) && (((to << 8)&(all_black|all_white))==0) ) return true;
        else return false;
    }
    else if((from&pawns_black) != 0){
        if ((to >> 8) == from && ((to & all_white) == 0))return true;
        else if ((to & all_white) != 0 &&(((from & (col >> 7)) == 0 && (to >> 7) == from)||((from & col) == 0 && (to >> 9) == from)))
    return true;
        else if ((from & (row >> 48)) != 0 && ((to >> 16) & from) != 0 && ((to & (all_black | all_white)) == 0) && (((to >> 8) & (all_black | all_white)) == 0)) return true;
        else return false;
    }
    else return false;
}

typedef struct node{
    uint64_t from;
    uint64_t to;
    vector<unique_ptr<node>> depth;
    node* parent;
}node;

string sqaure_name(uint64_t sqaure){
    uint64_t temp = col;
    int asci_col = 97;
    int asci_row = 49;
    for(int i = 0; i < 8;i++){
        if(sqaure & col>>i) break;
        else asci_col++;
    }
    for(int i = 0; i < 8;i++){
        if(sqaure & row>>i*8) break;
        else asci_row++;
    }
    string s(2,0);
    s[0] = asci_col;
    s[1] = asci_row;
    return s;
}

uint64_t pos(string sqaure){
    uint64_t col_temp = col >> sqaure[0]-'a';
    uint64_t row_temp = row >> ((sqaure[1]-'1')*8);
    return (col_temp&row_temp);
}

void print_board(uint64_t pawns_white, uint64_t pawns_black){
    for(uint64_t i = row >>63; i != 0; i = i << 1){
        if(((i>>1)&col)!=0) cout << endl;
        if((i&pawns_white) != 0) cout << "P" ;
        else if ((i&pawns_black) != 0) cout << "p"; 
        else cout << ".";
    }
}


float eval(uint64_t pawns_white,uint64_t pawns_black){
    float eval=0;
    for(uint64_t i = row <<7; i != 0; i = i >> 1){
        if((i&pawns_white)!= 0) eval++;
        if((i&pawns_black)!= 0) eval--;
    }
    return eval;
}

int main() {
    uint64_t pawns_white = row >> 8;
    uint64_t pawns_black = row >> 48;
    uint64_t all_white = pawns_white;
    uint64_t all_black = pawns_black;

    node main = {{},{},{},{}};

    for(uint64_t i = row <<7; i != 0; i = i >> 1)
        if((i & (pawns_white|pawns_black)) != 0)
            for(uint64_t j = row <<7; j != 0; j = j >> 1)
                if(valid_pawn_move(pawns_white,pawns_black,all_white,all_black,i,j)){
                    cout << sqaure_name(i) << "-" << sqaure_name(j) << endl;
                    main.depth.push_back(make_unique<node>(node{i, j, {}, &main}));;
                }
    cout << eval(pawns_white,pawns_black);
    string name;
    cin >> name;
    cout << pos(name);               
}   