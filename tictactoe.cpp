#include <iostream>
#include <cstdlib>
using namespace std;

char board[3][3];
string player1, player2;

void clearScreen(){
    system("cls");
}

void initializeBoard(){
    char ch = '1';
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            board[i][j] = ch++;
        }
    }
}

void displayBoard(){
    cout << "\n";
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            cout << " " << board[i][j] << " ";
            if(j<2) cout << "|";
        }
        cout << "\n";
        if(i<2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool checkWin(){
    for(int i=0;i<3;i++){
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2])
            return true;
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i])
            return true;
    }

    if(board[0][0]==board[1][1] && board[1][1]==board[2][2])
        return true;

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0])
        return true;

    return false;
}

bool isDraw(){
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

bool validMove(int choice){
    int row = (choice-1)/3;
    int col = (choice-1)%3;
    if(board[row][col]=='X' || board[row][col]=='O')
        return false;
    return true;
}

void makeMove(int choice, char mark){
    int row = (choice-1)/3;
    int col = (choice-1)%3;
    board[row][col] = mark;
}

int main(){
    char choice;
    do{
        initializeBoard();
        clearScreen();

        cout << "Enter Player 1 Name (X): ";
        cin >> player1;
        cout << "Enter Player 2 Name (O): ";
        cin >> player2;

        char currentPlayer = 'X';
        int move;

        while(true){
            clearScreen();
            displayBoard();

            if(currentPlayer=='X')
                cout << player1 << "'s Turn (X): ";
            else
                cout << player2 << "'s Turn (O): ";

            cin >> move;

            if(move<1 || move>9 || !validMove(move)){
                cout << "Invalid Move! Press Enter to try again.";
                cin.ignore();
                cin.get();
                continue;
            }

            makeMove(move,currentPlayer);

            if(checkWin()){
                clearScreen();
                displayBoard();
                if(currentPlayer=='X')
                    cout << player1 << " Wins!\n";
                else
                    cout << player2 << " Wins!\n";
                break;
            }

            if(isDraw()){
                clearScreen();
                displayBoard();
                cout << "Game Draw!\n";
                break;
            }

            currentPlayer = (currentPlayer=='X') ? 'O' : 'X';
        }

        cout << "\nDo you want to play again? (y/n): ";
        cin >> choice;

    }while(choice=='y' || choice=='Y');

    cout << "Thanks for Playing!\n";
    return 0;
}
