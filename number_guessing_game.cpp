
#include <iostream>
#include <random>
#include <limits>
using namespace std;

int main() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 100);

    int bestScore = numeric_limits<int>::max();
    char playAgain;

    cout << "================================\n";
    cout << "       NUMBER GUESSING GAME\n";
    cout << "================================\n";

    do {
        int secretNumber = dist(gen);
        int guess;
        int attempts = 0;

        cout << "\nI have selected a number between 1 and 100.\n";
        cout << "Try to guess it!\n";

        while (true) {
            cout << "\nEnter your guess: ";

            if (!(cin >> guess)) {
                if (cin.eof()) {
                    cout << "\nInput ended. Exiting game.\n";
                    return 0;
                }

                cout << "Invalid input! Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (guess < 1 || guess > 100) {
                cout << "Please enter a number between 1 and 100.\n";
                continue;
            }

            attempts++;

            if (guess > secretNumber) {
                cout << "Too High! Try again.\n";
            }
            else if (guess < secretNumber) {
                cout << "Too Low! Try again.\n";
            }
            else {
                cout << "\nCongratulations! You guessed correctly!\n";
                cout << "Secret Number: " << secretNumber << endl;
                cout << "Total Attempts: " << attempts << endl;

                if (attempts < bestScore) {
                    bestScore = attempts;
                    cout << "New Best Score!\n";
                }
                else {
                    cout << "Best Score: " << bestScore << endl;
                }

                break;
            }
        }

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;

        while (playAgain != 'y' && playAgain != 'Y' &&
               playAgain != 'n' && playAgain != 'N') {
            cout << "Please enter y or n: ";
            cin >> playAgain;
        }

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\n================================\n";
    cout << "Thank you for playing!\n";
    cout << "Your Best Score: " << bestScore << " attempts\n";
    cout << "================================\n";

    return 0;
}
