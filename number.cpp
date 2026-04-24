#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    int secret = rand() % 100 + 1;
    int guess, attempts = 0;

    cout << "================================" << endl;
    cout << "    NUMBER GUESSING GAME" << endl;
    cout << "================================" << endl;
    cout << "I've picked a number between 1 and 100." << endl;
    cout << "Can you guess it?" << endl << endl;

    do {
        cout << "Enter your guess: ";
        cin >> guess;
        attempts++;

        if (guess < 1 || guess > 100) {
            cout << "Please enter a number between 1 and 100!" << endl;
            attempts--;
        } else if (guess < secret) {
            cout << "Too LOW! Try higher." << endl;
        } else if (guess > secret) {
            cout << "Too HIGH! Try lower." << endl;
        } else {
            cout << "\n Correct! The number was " << secret << "." << endl;
            cout << "You got it in " << attempts << " attempt(s)!" << endl;
        }

    } while (guess != secret);

    return 0;
}