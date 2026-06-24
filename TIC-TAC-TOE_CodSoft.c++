#include <iostream>

using namespace std;

char board[3][3] = { {'1', '2', '3'}, 
                     {'4', '5', '6'}, 
                     {'7', '8', '9'} };

char current_marker;
int current_player;

void drawBoard() {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " \n";
    cout << "\n";
}

bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    }
    return false;
}

int checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return current_player;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return current_player;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return current_player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return current_player;

    return 0;
}

void game() {
    cout << "Player 1, choose your marker (X or O): ";
    cin >> current_marker;

    while (current_marker != 'X' && current_marker != 'O') {
        cout << "Invalid marker! Please choose 'X' or 'O': ";
        cin >> current_marker;
    }

    current_player = 1;
    drawBoard();

    int player_won = 0;

    for (int turn = 0; turn < 9; turn++) {
        int slot;
        cout << "Player " << current_player << "'s turn (" << current_marker << "). Enter slot (1-9): ";
        cin >> slot;

        while (slot < 1 || slot > 9 || !placeMarker(slot)) {
            cout << "Invalid move! Slot is either out of bounds or taken. Try again: ";
            cin >> slot;
        }

        drawBoard();
        player_won = checkWinner();

        if (player_won != 0) {
            cout << "Congratulations! Player " << player_won << " wins!\n";
            break;
        }

        current_player = (current_player == 1) ? 2 : 1;
        current_marker = (current_marker == 'X') ? 'O' : 'X';
    }

    if (player_won == 0) {
        cout << "It's a tie game!\n";
    }
}

int main() {
    cout << "=== Welcome to Tic-Tac-Toe ===\n";
    game();
    return 0;
}