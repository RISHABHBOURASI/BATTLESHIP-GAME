#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 5; // 5x5 grid for simplicity

char playerBoard[SIZE][SIZE];
char aiBoard[SIZE][SIZE];
char aiVisible[SIZE][SIZE];

void initBoard(char board[SIZE][SIZE]) {
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            board[i][j] = '~';
}

void printBoard(char board[SIZE][SIZE], bool hideShips=true) {
    cout << "  ";
    for(int i=0;i<SIZE;i++) cout << i << " ";
    cout << endl;
    for(int i=0;i<SIZE;i++){
        cout << i << " ";
        for(int j=0;j<SIZE;j++){
            if(hideShips && board[i][j]=='S') cout << "~ ";
            else cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

void placeShip(char board[SIZE][SIZE]) {
    int x = rand()%SIZE;
    int y = rand()%SIZE;
    board[x][y] = 'S';
}

bool attack(char board[SIZE][SIZE], int x, int y) {
    if(board[x][y]=='S'){
        cout << "Hit!" << endl;
        board[x][y]='X';
        return true;
    } else {
        cout << "Miss!" << endl;
        board[x][y]='O';
        return false;
    }
}

int main() {
    srand(time(0));
    initBoard(playerBoard);
    initBoard(aiBoard);
    initBoard(aiVisible);

    placeShip(playerBoard);
    placeShip(aiBoard);

    int playerHits=0, aiHits=0;
    while(playerHits<1 && aiHits<1){
        int x,y;
        cout << "Your Board:" << endl;
        printBoard(playerBoard,false);
        cout << "AI Board:" << endl;
        printBoard(aiVisible);

        cout << "Enter coordinates to attack (x y): ";
        cin >> x >> y;
        if(attack(aiBoard,x,y)) playerHits++;

        // AI turn
        int ax = rand()%SIZE;
        int ay = rand()%SIZE;
        cout << "AI attacks: " << ax << " " << ay << endl;
        if(attack(playerBoard,ax,ay)) aiHits++;
    }

    if(playerHits>=1) cout << "You sank the ship! You win!" << endl;
    else cout << "AI sank your ship! You lose!" << endl;

    return 0;
}
