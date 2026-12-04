#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

// Function to display the current state of the 3x3 Tic-Tac-Toe board
// Takes a 2D char array (3x3) and prints it in a grid format
void display_board(char arr[3][3]){
	
        cout << " " << arr[0][0] << " | " << arr[0][1] << " | " << arr[0][2] << " \n";
        cout << "---+---+---\n";
        cout << " " << arr[1][0] << " | " << arr[1][1] << " | " << arr[1][2] << " \n";
        cout << "---+---+---\n";
        cout << " " <<arr[2][0] << " | " << arr[2][1] << " | " << arr[2][2] << " \n\n";
	
}

// Function to switch the current player's mark between 'X' and 'O'
// Takes a reference to the player_mark variable so it can modify it directly
void switchPlayer(char &player_mark) {

    if (player_mark == 'X') {
        player_mark = 'O';   // If current player is X, switch to O
    } else {
        player_mark = 'X';   // Otherwise (current player is O), switch to X
    }
}



int main() {
    
    // Single array acting as both the board and the position guide (A-I)
    // Initialized with numbers 1-9 so players can see which position to choose
    char game_array[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };
    
    int moves = 0;              // Counter for total moves made (max 9)
    char choice;                // Stores the player's input character
    char player_mark = 'X';     // Starting player is 'X'
    bool game_won = false;      // Flag to track if someone has won
    string message="";          // Stores a message to display on the next loop iteration
    cout << " Game Started! " << endl;

    // Main game loop - continues until all 9 moves are made
    while (moves < 9) {
    	 system("cls");   // Clear the console screen (Windows-specific command)
    	 
		 // If there is a pending message (e.g., invalid input or taken spot), display it
		 if (!message.empty()) { //.empty(): A built-in function on std::string that returns true if the string has 0 characters (""), and false if it has any characters in it.
            cout << message << "\n\n";
            message = "";   // Clear the message after displaying it
        }
        
        // Print the current board
        cout << "\nCurrent Board:\n";
        display_board(game_array);
        

        // Prompt the current player to enter their move
        cout << "Player "<<player_mark<<","<<"Enter letter (1-9): ";
        cin >> choice;

        int row = -1, col = -1;   // Initialize row/col to -1 (invalid) to detect bad input
        
        // Map user input to array indices safely
        switch (choice) {
            case '1': row = 0; col = 0; break;   // Top-left
            case '2': row = 0; col = 1; break;   // Top-middle
            case '3': row = 0; col = 2; break;   // Top-right
            case '4': row = 1; col = 0; break;   // Middle-left
            case '5': row = 1; col = 1; break;   // Center
            case '6': row = 1; col = 2; break;   // Middle-right
            case '7': row = 2; col = 0; break;   // Bottom-left
            case '8': row = 2; col = 1; break;   // Bottom-middle
            case '9': row = 2; col = 2; break;   // Bottom-right
            default:
            	// If input is not 1-9, set error message and restart loop
            	message="Invalid input.Please enter a integer between 1 and 9.";
            	
                continue;   // Skip the rest of the loop and ask again
        }

        // Check if the spot is available (not already taken by 'X' or 'O')
        if (game_array[row][col] != 'X' && game_array[row][col] != 'O') {
            
            // Place the marker
            game_array[row][col] = player_mark;
            moves++;   // Increment the move counter
            } else {
        	     // Spot is already taken - set error message and skip turn
        	     message="That spot is already taken! Choose another one.\n\n";
                 
                   }
            
            // Check for a win (Rows, Columns, and Diagonals)
            // Checks all 8 possible winning lines for the current player's mark
            if ((game_array[0][0] == player_mark && game_array[0][1] == player_mark && game_array[0][2] == player_mark) ||   // Top row
                (game_array[1][0] == player_mark && game_array[1][1] == player_mark && game_array[1][2] == player_mark) ||   // Middle row
                (game_array[2][0] == player_mark && game_array[2][1] == player_mark && game_array[2][2] == player_mark) ||   // Bottom row
                (game_array[0][0] == player_mark && game_array[1][0] == player_mark && game_array[2][0] == player_mark) ||   // Left column
                (game_array[0][1] == player_mark && game_array[1][1] == player_mark && game_array[2][1] == player_mark) ||   // Middle column
                (game_array[0][2] == player_mark && game_array[1][2] == player_mark && game_array[2][2] == player_mark) ||   // Right column
                (game_array[0][0] == player_mark && game_array[1][1] == player_mark && game_array[2][2] == player_mark) ||   // Main diagonal
                (game_array[0][2] == player_mark && game_array[1][1] == player_mark && game_array[2][0] == player_mark)) {   // Anti-diagonal
                
                game_won = true;   // Mark that the game has been won
                break;             // Exit the loop early because someone won!
            }
            
            // Switch player turn (only reached if no win occurred)
            switchPlayer(player_mark);
        
        
    }

    // Final board display after the game ends
    cout << "\nGame Over! Final Board:\n";
    display_board(game_array);
    
    // Announce winner or draw
    if (game_won) {
        cout << " Player " << player_mark << " Wins! Congratulations! \n";
    } else {
        cout << " It's a Draw! ??\n";   // Reached when all 9 moves made with no winner
    }

    return 0;   // Successful program termination
}
