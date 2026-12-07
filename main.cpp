#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

void print_map(vector<vector<char>> a) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }
}

bool is_move_correct(const vector<vector<char> >& map, int cellNumber){
    cellNumber -= '0';
    int x = (cellNumber - 1) / 3;
    int y = (cellNumber - 1) % 3;
    if(map[x][y] != 'X' && map[x][y] != 'O') return true;
    else return false;
}
char get_player_cell_number(const vector<vector<char> >& map){
    string n1;
    char n;
    cout << "Введите цифру вашего хода:" << endl;
    while (true){
        
        getline(cin, n1);
        if(n1.size() > 1 || n1[0] > '9' || n1[0] <= '0'){
            cout << "Неверный ввод. Пожалуйста, введите цифру от 1 до 9." << endl;
            continue;
        }
        else{
            n = n1[0];
            if(is_move_correct(map, n)) break;
            else {
                cout << "Неверный ввод. Пожалуйста, введите цифру пустой ячейки." << endl;
                continue;
            }
        }
    }
    return n;
}
void make_move(vector<vector<char> >& map, char cellNumber, bool isZero){
    cellNumber -= 48;
    int x = (cellNumber - 1) / 3;
    int y = (cellNumber - 1) % 3;
    if(isZero){
        map[x][y] = 'O';

    }
    else  map[x][y] = 'X';

}
bool is_line(char a, char b, char c) {
    return a == b && b == c && (a == 'X' || a == 'O');
}

bool has_winner(const vector<vector<char>>& map) {
    for (int i = 0; i < 3; i++) {
        if (is_line(map[i][0], map[i][1], map[i][2])) return true;
        if (is_line(map[0][i], map[1][i], map[2][i])) return true;
    }
    if (is_line(map[0][0], map[1][1], map[2][2])) return true;    
    if (is_line(map[0][2], map[1][1], map[2][0])) return true;      
    return false;
}
void game(){
    vector<vector<char>> map = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
    };
    bool isZero = false;
    for(int i = 0; i < 9; i++){
        cout << (isZero ? "Ходят нолики" : "Ходят крестики") << endl;
        print_map(map);
        int cellNumber = get_player_cell_number(map);
        make_move(map, cellNumber, isZero);
        if(has_winner(map)){
            print_map(map);
            cout << (isZero ? "Нолики победили!" : "Крестики победили!") << endl;
            return;
        }
        isZero = !isZero;
    }
    print_map(map);
    cout << "Ничья!"  << endl;
    return;
}
int main(){
    while(true){
        game();
        cout << "Сыграть ещё раз? y/n: ";
        char n;
        while (true){
        cin >> n;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if(n != 'y' && n != 'n'){
            cout << "Введите корректно!" << endl;
            continue;
        }
        else break;
    }
        if(n == 'y') continue;
        else break;
    }
    return 0;
}