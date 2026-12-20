#ifndef ANATOMY_GAME_H
#define ANATOMY_GAME_H

#include <array>
#include <iostream>
#include <string>

using namespace std;

// Class with private and public data members and constructors
class AnatomyItem {
private:
    string word;
    string region;

public:
    static int totalCreated; // Static counter for created items

    AnatomyItem();
    AnatomyItem(const string& w, const string& r);

    string getWord() const;
    string getRegion() const;
    void setItem(const string& w, const string& r);

    // Overloaded operators for interface clarity
    bool operator==(const string& userInput) const;
    friend ostream& operator<<(ostream& os, const AnatomyItem& item);
};

class AnatomyGame {
private:
    static const size_t MAX_BANK = 100; // Constant capacity for fixed array
    array<AnatomyItem, MAX_BANK> bank;
    size_t bankCount;
    string csvFilename;
    array<int, 3> stats; // [0] = correct, [1] = wrong, [2] = skipped

public:
    string gameTitle;
    static const int SCORE_PER_QUESTION = 10;

    AnatomyGame(const string& filename = "anatomy_region_only.csv");

    // Recursion helper to lowercase strings
    static string toLowerRecursive(const string& str, size_t index = 0);

    // Pass-by-value helper to scramble letters simply
    string scrambleWord(string word) const;

    // Pass-by-reference helper to update score
    void updateScore(int& score, bool isCorrect) const;

    // Pointer helper to display a question
    void showQuestionByPointer(const AnatomyItem* itemPtr, size_t qNum, size_t total) const;

    // Core game features
    void loadOrCreateCSV();
    void startQuiz();
    void addWordInteractive();
    void displayAllWords() const;
};

#endif
