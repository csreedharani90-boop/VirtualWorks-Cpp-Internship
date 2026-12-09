#include <iostream>
#include <limits>
using namespace std;

char board[3][3];
int scoreX = 0, scoreO = 0, draws = 0;

void resetBoard() {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) board[r][c] = ' ';
}

void printBoard() {
    cout << "\n     1   2   3\n";
    for (int r = 0; r < 3; ++r) {
        cout << " " << r + 1 << "   ";
        for (int c = 0; c < 3; ++c) {
            cout << board[r][c];
            if (c < 2) cout << " | ";
        }
        cout << '\n';
        if (r < 2) cout << "    ---+---+---\n";
    }
}

bool hasWon(char player) {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    return (board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
           (board[0][2] == player && board[1][1] == player && board[2][0] == player);
}

bool isFull() {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == ' ') return false;
    return true;
}

int main() {
    char playAgain = 'y';
    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard();
        char player = 'X';
        bool finished = false;
        cout << "\n=== TIC-TAC-TOE ===\nPlayers take turns. Enter row and column (1-3).\n";
        while (!finished) {
            printBoard();
            int row, col;
            cout << "\nPlayer " << player << ", enter row and column: ";
            if (!(cin >> row >> col)) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter two numbers from 1 to 3.\n";
                continue;
            }
            if (row < 1 || row > 3 || col < 1 || col > 3) {
                cout << "Move is outside the board. Try again.\n";
                continue;
            }
            if (board[row - 1][col - 1] != ' ') {
                cout << "That square is already taken. Try again.\n";
                continue;
            }
            board[row - 1][col - 1] = player;
            if (hasWon(player)) {
                printBoard();
                cout << "\nPlayer " << player << " wins!\n";
                if (player == 'X') ++scoreX; else ++scoreO;
                finished = true;
            } else if (isFull()) {
                printBoard();
                cout << "\nThe game is a draw!\n";
                ++draws;
                finished = true;
            } else {
                player = (player == 'X') ? 'O' : 'X';
            }
        }
        cout << "\nScore: X = " << scoreX << " | O = " << scoreO << " | Draws = " << draws << '\n';
        cout << "Play again? (y/n): ";
        cin >> playAgain;
        if (!cin) break;
    }
    cout << "Thanks for playing!\n";
    return 0;
}
