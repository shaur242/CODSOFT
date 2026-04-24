#include <iostream>
#include <vector>
#include <limits>
using namespace std;

// Function to create a 3x3 grid as the game board
vector<vector<char>> createBoard() {
    return vector<vector<char>>(3, vector<char>(3, ' '));
}

// Function to display the current state of the board
void displayBoard(const vector<vector<char>>& board) {
    cout << "\n";
    cout << "     0   1   2\n";
    cout << "   +---+---+---+\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << i << " | " << board[i][0] << " | " 
             << board[i][1] << " | " << board[i][2] << " |\n";
        cout << "   +---+---+---+\n";
    }
    cout << "\n";
}

// Function to get player input
void getPlayerInput(char player, const vector<vector<char>>& board, int& row, int& col) {
    while (true) {
        cout << "Player " << player << "'s turn\n";
        cout << "Enter row (0-2): ";
        cin >> row;
        
        // Check for input failure
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter numbers only.\n";
            continue;
        }
        
        cout << "Enter column (0-2): ";
        cin >> col;
        
        // Check for input failure
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter numbers only.\n";
            continue;
        }
        
        // Validate range
        if (row < 0 || row > 2 || col < 0 || col > 2) {
            cout << "Invalid input! Please enter numbers between 0 and 2.\n";
            continue;
        }
        
        // Check if position is already taken
        if (board[row][col] != ' ') {
            cout << "That position is already taken! Choose another.\n";
            continue;
        }
        
        break;
    }
}

// Function to update the game board
void updateBoard(vector<vector<char>>& board, int row, int col, char player) {
    board[row][col] = player;
}

// Function to check if the current player has won
bool checkWin(const vector<vector<char>>& board, char player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
    }
    
    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }
    
    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return true;
    }
    
    return false;
}

// Function to check if the game is a draw
bool checkDraw(const vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

// Function to display the result
void displayResult(string result, char player = ' ') {
    cout << "\n========================================\n";
    if (result == "win") {
        cout << " Player " << player << " WINS! \n";
    } else if (result == "draw") {
        cout << " It's a DRAW! \n";
    }
    cout << "========================================\n\n";
}

// Function to ask if players want to play again
bool playAgain() {
    char response;
    while (true) {
        cout << "Do you want to play again? (y/n): ";
        cin >> response;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        
        response = tolower(response);
        if (response == 'y') {
            return true;
        } else if (response == 'n') {
            return false;
        } else {
            cout << "Please enter 'y' or 'n'\n";
        }
    }
}

int main() {
    cout << "\n========================================\n";
    cout << "  WELCOME TO TIC-TAC-TOE!\n";
    cout << "========================================\n";
    cout << "\nTwo players game: X vs O\n";
    cout << "Enter row and column numbers (0-2) to make your move\n\n";
    
    while (true) {
        // Initialize game
        vector<vector<char>> board = createBoard();
        char currentPlayer = 'X';
        bool gameOver = false;
        
        // Game loop
        while (!gameOver) {
            displayBoard(board);
            
            // Get player input
            int row, col;
            getPlayerInput(currentPlayer, board, row, col);
            
            // Update board
            updateBoard(board, row, col, currentPlayer);
            
            // Check for win
            if (checkWin(board, currentPlayer)) {
                displayBoard(board);
                displayResult("win", currentPlayer);
                gameOver = true;
            }
            // Check for draw
            else if (checkDraw(board)) {
                displayBoard(board);
                displayResult("draw");
                gameOver = true;
            }
            else {
                // Switch players
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }
        
        // Ask to play again
        if (!playAgain()) {
            cout << "\nThanks for playing! Goodbye! \n\n";
            break;
        }
    }
    
    return 0;
}
