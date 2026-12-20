#include "AnatomyGame.h"
#include <iostream>
#include <string>
#include <windows.h> // Set console code page for UTF-8

using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    AnatomyGame game("anatomy_region_only.csv");
    int choice = 0;

    cout << "========================================\n";
    cout << "  " << game.gameTitle << "\n";
    cout << "========================================\n";

    while (choice != 4) {
        cout << "\nMenu:\n";
        cout << "1. Start scrambled spelling quiz\n";
        cout << "2. Add term and region\n";
        cout << "3. Show word bank\n";
        cout << "4. Exit\n";
        cout << "Choice (1-4): ";

        if (!(cin >> choice)) {
            cin.clear();
            string dummy;
            getline(cin, dummy); // Clear invalid line simply
            cout << "Invalid input. Enter 1 to 4.\n";
            continue;
        }

        string newline;
        getline(cin, newline); // Consume trailing newline

        switch (choice) {
            case 1:
                game.startQuiz();
                break;
            case 2:
                game.addWordInteractive();
                break;
            case 3:
                game.displayAllWords();
                break;
            case 4:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Please choose between 1 and 4.\n";
                break;
        }
    }

    return 0;
}
