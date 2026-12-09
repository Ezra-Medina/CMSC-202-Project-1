/*
Title: Tic Tac Toe
Author: Ezra Medina
Date: 12 February 2025
Desc: A basic playable version of the game Tic Tac Toe
*/

// Libraries
#include <iostream>
#include <ctime>
#include <string>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

// Global Constants
const int numRows = 3;
const char symbol1 = 'X';
const char symbol2 = 'O';

// Prototypes
int mainMenu();
void saveGame(char board[][numRows]);
void displayBoard();
int clearBoard();
int chooseSymbol();
int playGame();
void makeMove(char symbol, char board[][numRows]);
char checkWin(char board[][numRows]);

/* 
Funciton Name: main
Pre-Condition: player runs the file
Post-Condition: the program will end
*/
int main(){
    cout << "Welcome to Tic Tac Toe" << endl;

    // calls the playGame function
    playGame();
    return 0;
}

/* 
Funciton Name: mainMenu
Pre-Condition: mainMenu is called by playGame
Post-Condition: Entering a 1 will return a 1, resulting in playing a round of tic-tac-toe. Entering a 2 will return a 2,
                resulting in the end of the program.
*/
int mainMenu(){
    // Variables
    int choice = 0;

    // do while loop to determine if the user wants to play or not
    do{
         cout << "What would you like to do? " << endl;
         cout << "1.  Play New Game" << endl;
         cout << "2.  Quit" << endl;
         cin >> choice;
         
         // switch statement that has 2 cases and a default case
         switch(choice){
         case 1:
            cout << "Loading ..." << endl;
            return 1;
            break;
         
         case 2:
            cout << "Thank you for playing Tic Tac Toe" << endl;
            return 0;
            break;
         
         default:
            cout << "Please input either 1 or 2 \n" << endl;

   }
   }while(choice != 1 && choice != 2);
   cout << endl;
   return 0;

}

/* 
Funciton Name: chooseSymbol
Pre-Condition: player chooses to play tic-tac-toe
Post-Condition: player 1 chooses their respected symbol,
    and player 2 is given the remaining symbol.
*/
int chooseSymbol(){
    // variables
    char symbol;

    // do while loop to determine user's symbol
    do{
        cout << "What Symbol would you like to use" << endl;
        cin >> symbol;

        // if player chooses X
        if(symbol == symbol1){
            cout << "Player 1 chose "<<  symbol1 << "." << endl;
            cout << '\n';
        }
        // if player chooses O
        else if(symbol == symbol2){
            cout << "Player 1 chose " << symbol2 << "." << endl;
            cout << '\n';
        }
        // if player chooses invalid input
        else{
            cout << "Invalid Character" << endl;
        }

    // while loop that cycles until a valid input
    }while(symbol != symbol1 && symbol != symbol2);
    return symbol;
}

/* 
Funciton Name: displayBoard
Pre-Condition: A player has made a valid move on the board
Post-Condition: board will display all avalible and used board spots
*/
void displayBoard(char board[][3]){
    cout << "Current Board: " << endl;

    //displays board
    int numRows = 3;
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < 3; j++){
            cout << board[i][j] << ' ';
        }
        cout << endl;
    }
}

/* 
Funciton Name: maveMove
Pre-Condition: players have chosen their symbols to play tic-tac-toe
Post-Condition: declares that the player has made a valid move
*/
void makeMove(char symbol, char board[][numRows]){
    
    //variables
    int row;
    int col;
    
        // do while loop
        do{
            cout << "Player " << symbol << ", enter row and column (0 - 2)"<< endl;
            cin >> row;
            cin >> col;

            // if player inputs an invalid input
            if((row > 2 || row < 0) || (col > 2 || col < 0 ) || (board[row][col] != '_')){
                cout << "Invalid input. Please try again" << endl;
                displayBoard(board);   
        }

    // while loop that cycles until player puts a valid input
    }while((row > 2 || row < 0) || (col > 2 || col < 0 ) || (board[row][col] != '_'));
    board[row][col] = symbol;
}

/* 
Funciton Name: clearBoard
Pre-Condition: A win or draw must be declared on the board
Post-Condition: All X's and O's on the board is replaced with a blank board 
    consisting of only '_'
*/
void clearBoard(char board[][numRows]){

    //replaces all the symbols with '_'
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < 3; j++){
            board[i][j] = '_';
        }
    }
}

/* 
Funciton Name: playGame
Pre-Condition: playGame is called by main
Post-Condition: player's will complete one rotation of a match of
    tic-tac-toe
*/
int playGame(){
    // variables
    char board[3][3];
    int choice;

    // do while loop if player chooses to play tic-tac toe
    do{
        choice = mainMenu();

        // if player opts out of playing tic-tac-toe
        if(choice == 0){
            return 0;
        }

        // loop continues if player continues
        char player1 = chooseSymbol();

        //variables
        char player2;
        char status = '0';
        int numRows = 3;

        //determines player 2's symbols depending on what player 1 input
        if (player1 == symbol1){
            player2 = symbol2;
        }
        else{
            player2 = symbol1;
        }

        //creates board
        for(int i = 0; i < numRows; i++){
            for(int j = 0; j < 3; j++){
                board[i][j] = '_';
            }
            }
        
        // displays a copy of the board
        displayBoard(board);

        //do while loop that plays a round of tic-tac-toe
        do{
            makeMove(player1, board);
            status = checkWin(board);
            saveGame(board);
            displayBoard(board);
            
            //continues playing if the first player hasn't won
            if(status == '0'){
                cout << "Loading Player 2..." << endl;
                makeMove(player2, board);
                status = checkWin(board);
                saveGame(board);
                displayBoard(board);
            }

            // checks if the first player has won
            if(status == symbol1){
                cout << symbol1 << " has won!!"<< endl;
            }

            // checks if the second player has won
            else if(status == symbol2){
                cout << symbol2 << " has won!!" << endl;
            }

            // checks if there is a draw
            else if(status == 'd'){
                cout << "This is a draw" << endl;
            }
        }while(checkWin(board) == '0');

        // message if player opts out
        cout << "Thank you for playing Tic-Tac-Toe" << endl;

        // clears the board
        clearBoard(board);
    }while(choice == 1);
        return 0;
}

/* 
Funciton Name: checkWin
Pre-Condition: all '_' spots on the board is filled with either an
    X or an O
Post-Condition: will return either a win for X, O, or a draw
*/
char checkWin(char board[][numRows]){

    //check rows
    for(int i = 0; i < numRows; i++){
        if ((symbol1 == board[i][0]) && (symbol1 == board[i][1]) && (symbol1 == board[i][2])){
            return symbol1;
        }
        if ((symbol2 == board[i][0]) && (symbol2 == board[i][1]) && (symbol2 == board[i][2])){

            return symbol2;
        }
    }

    //check columns
    for(int i = 0; i < numRows; i++){
        if ((symbol1 == board[0][i]) && (symbol1 == board[1][i]) && (symbol1 == board[2][i])){
            return symbol1;
        }
        if ((symbol2 == board[0][i]) && (symbol2 == board[1][i]) && (symbol2 == board[2][i])){
            return symbol2;
        }
    }

    //check diagonals
    if((symbol1 == board[0][0]) && (symbol1 == board[1][1]) && (symbol1 == board[2][2])){
        return symbol1;
    }
    else if((symbol1 == board[0][2]) && (symbol1 == board[1][1]) && (symbol1 == board[2][0])){
        return symbol1;
    }
    if((symbol2 == board[0][0]) && (symbol2 == board[1][1]) && (symbol2 == board[2][2])){
        return symbol2;
    }
    else if((symbol2 == board[0][2]) && (symbol2 == board[1][1]) && (symbol2 == board[2][0])){
        return symbol2;
    }

    //check continuation
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < 3; j++){
            if(board[i][j] == '_'){
                return '0';
            }
        }
    }

    //check draw
    return 'd';
}

/* 
Funciton Name: save
Pre-Condition: a player has moved their respected symbol on the board
Post-Condition: will output a .txt file that saves the game.
*/
void saveGame(char board[][numRows]){
    //variables
    int numRows = 3;

    //creates and opens .txt file
    ofstream gameSave("proj1_data.txt");
    gameSave.is_open();

    //saves game or outputs error if unable to save
    if(gameSave.is_open()){
        cout << "saving game..."<< endl;
    }
    else{
        cout << "Error 404" << endl;
    }

    //copies the board onto the text file
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < 3; j++){
            gameSave << board[i][j] << ' ';
        }
        gameSave << endl;
        }
        gameSave.close();
    }