// Do we have to specify if we used AI for comments?
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// Define a constant SIZE for the Tic-Tac-Toe board (3x3 = 9 cells)
// Using a constant here makes it easier to change the board size in the future if desired
const int SIZE = 9;

// Function declarations (prototypes)
// These allow us to define the main logic first and the functions later

int getPlayerInput(string playerName);                        // Asks a player for a move and validates input

bool isLegalMove(char board[], int location);                 // Checks if the selected cell is empty

void placeMarkOnBoard(char board[], char playerMark, int location); // Places the player's symbol on the board

void clearBoard(char board[]);                                // Fills the board with default numbers 1-9

bool hasThreeInRow(char board[], char playerMark);            // Checks all possible winning combinations

void displayBoard(char board[]);                              // Prints the board in a readable format

void displayGameStats(int ties, int player1Score, int player2Score); // Displays current game scores

int main() {
    // Get player names to personalize game experience
    string player1, player2;
    cout << "Enter name for Player 1 (X): ";
    cin >> player1;
    cout << "Enter name for Player 2 (O): ";
    cin >> player2;

    // Initialize score counters and tie counter
    int player1Score = 0, player2Score = 0, ties = 0;

    // Variable to control whether players want to play again
    string playAgain = "Y";

    // Boolean to track which player starts the game
    bool player1Starts = true;

    // Outer loop: allows players to play multiple rounds
    while (playAgain == "Y" || playAgain == "y") {
        // Initialize board as a 1D array of characters
        // Using 1D instead of 2D simplifies index calculation for a 3x3 board
        char board[SIZE];

        // Fill the board with numbers 1-9, which serve as cell labels
        clearBoard(board);

        int moves = 0;        // Tracks total moves to determine tie
        bool gameWon = false; // Tracks whether the current game has a winner

        // Determine who starts first for this round
        char currentMark = player1Starts ? 'X' : 'O';
        string currentPlayer = player1Starts ? player1 : player2;

        // Inner loop: runs until board is full or someone wins
        while (moves < SIZE && !gameWon) {
            displayBoard(board);                  // Show board so players can see available moves
            int move = getPlayerInput(currentPlayer); // Ask current player for their move

            // Input validation: check if move is legal
            while (!isLegalMove(board, move)) {
                cout << "Position already taken. Try again.\n";
                move = getPlayerInput(currentPlayer); // Keep asking until legal
            }

            // Update board with current player's mark
            placeMarkOnBoard(board, currentMark, move);
            moves++; // Increment moves to track game progress

            // Check if the current move caused a win
            if (hasThreeInRow(board, currentMark)) {
                displayBoard(board);               // Show winning board
                cout << currentPlayer << " wins!\n"; // Announce winner
                if (currentMark == 'X') player1Score++;
                else player2Score++;
                gameWon = true;                    // Stop inner loop
            }
            // Check for tie (all cells filled and no winner)
            else if (moves == SIZE) {
                displayBoard(board);
                cout << "It's a tie!\n";
                ties++; // Increment tie counter
            }

            // Switch turn if game is not over
            if (!gameWon) {
                if (currentMark == 'X') {
                    currentMark = 'O';
                    currentPlayer = player2;
                }
                else {
                    currentMark = 'X';
                    currentPlayer = player1;
                }
            }
        }

        // After the round, display game statistics
        displayGameStats(ties, player1Score, player2Score);

        // Alternate starting player for fairness in next round
        player1Starts = !player1Starts;

        // Ask if players want to continue
        cout << "Play again? (Y/N): ";
        cin >> playAgain;
    }

    return 0; // Exit program
}

// Function to get player's move input with input validation
int getPlayerInput(string playerName) {
    int pos;
    cout << playerName << ", enter your move (1-9): ";
    cin >> pos;

    // Loop until player enters a number in the valid range
    while (pos < 1 || pos > 9) {
        cout << "Invalid input. Enter a number 1-9: ";
        cin >> pos;
    }
    return pos; // Return the validated move
}

// Function to check if the selected board cell is available
bool isLegalMove(char board[], int location) {
    // Convert 1-based user input to 0-based array index
    // Check that cell does not already contain 'X' or 'O'
    return board[location - 1] != 'X' && board[location - 1] != 'O';
}

// Function to place a player's mark on the board
void placeMarkOnBoard(char board[], char playerMark, int location) {
    // Adjust for 0-based array index
    board[location - 1] = playerMark;
}

// Function to reset board to initial state
void clearBoard(char board[]) {
    // Fill each cell with numbers 1-9 (as char)
    for (int i = 0; i < SIZE; i++) {
        board[i] = '1' + i;
    }
}

// Function to check for all winning conditions for a player
bool hasThreeInRow(char board[], char playerMark) {
    // Check horizontal rows
    if (board[0] == playerMark && board[1] == playerMark && board[2] == playerMark) return true;
    if (board[3] == playerMark && board[4] == playerMark && board[5] == playerMark) return true;
    if (board[6] == playerMark && board[7] == playerMark && board[8] == playerMark) return true;

    // Check vertical columns
    if (board[0] == playerMark && board[3] == playerMark && board[6] == playerMark) return true;
    if (board[1] == playerMark && board[4] == playerMark && board[7] == playerMark) return true;
    if (board[2] == playerMark && board[5] == playerMark && board[8] == playerMark) return true;

    // Check diagonals
    if (board[0] == playerMark && board[4] == playerMark && board[8] == playerMark) return true;
    if (board[2] == playerMark && board[4] == playerMark && board[6] == playerMark) return true;

    return false; // No winning condition met
}

// Function to display the board in human-readable format
void displayBoard(char board[]) {
    // Board is displayed upside-down intentionally to match traditional layout
    cout << board[6] << " | " << board[7] << " | " << board[8] << endl;
    cout << "---+---+---" << endl;
    cout << board[3] << " | " << board[4] << " | " << board[5] << endl;
    cout << "---+---+---" << endl;
    cout << board[0] << " | " << board[1] << " | " << board[2] << endl;
}

// Function to display game statistics after each round
void displayGameStats(int ties, int player1Score, int player2Score) {
    cout << "\nGame Stats:\n";
    cout << "Player 1 (X) wins: " << player1Score << endl;
    cout << "Player 2 (O) wins: " << player2Score << endl;
    cout << "Ties: " << ties << "\n\n";
}


