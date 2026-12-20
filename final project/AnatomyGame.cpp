#include "AnatomyGame.h"
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>

using namespace std;

// Initialize static member outside the class
int AnatomyItem::totalCreated = 0;

// Default constructor
AnatomyItem::AnatomyItem() : word(""), region("") {
    ++totalCreated;
}

// Parameterized constructor
AnatomyItem::AnatomyItem(const string& w, const string& r)
    : word(w), region(r) {
    ++totalCreated;
}

string AnatomyItem::getWord() const {
    return word;
}

string AnatomyItem::getRegion() const {
    return region;
}

void AnatomyItem::setItem(const string& w, const string& r) {
    word = w;
    region = r;
}

// Case-insensitive comparison using overloaded == and recursion
bool AnatomyItem::operator==(const string& userInput) const {
    return AnatomyGame::toLowerRecursive(word) == AnatomyGame::toLowerRecursive(userInput);
}

// Overloaded << for formatted output
ostream& operator<<(ostream& os, const AnatomyItem& item) {
    os << left << setw(22) << item.word << " | " << item.region;
    return os;
}

AnatomyGame::AnatomyGame(const string& filename)
    : bankCount(0), csvFilename(filename), gameTitle("Anatomy Spelling Game") {
    // Seed rand once using current time
    srand(static_cast<unsigned int>(time(0)));

    for (size_t i = 0; i < stats.size(); ++i) {
        stats[i] = 0;
    }
    loadOrCreateCSV();
}

// Recursive lowercase conversion
string AnatomyGame::toLowerRecursive(const string& str, size_t index) {
    if (index >= str.size()) {
        return "";
    }
    char ch = static_cast<char>(tolower(static_cast<unsigned char>(str[index])));
    return string(1, ch) + toLowerRecursive(str, index + 1);
}

// Pass-by-value: swap characters using simple loops and rand
string AnatomyGame::scrambleWord(string word) const {
    if (word.size() <= 1) {
        return word;
    }

    string scrambled = word;
    int tries = 0;
    do {
        for (size_t i = 0; i < scrambled.size(); ++i) {
            size_t j = static_cast<size_t>(rand()) % scrambled.size();
            if (scrambled[i] != ' ' && scrambled[j] != ' ') {
                char temp = scrambled[i];
                scrambled[i] = scrambled[j];
                scrambled[j] = temp;
            }
        }
        ++tries;
    } while (scrambled == word && tries < 10);

    return scrambled;
}

// Pass-by-reference: add points when answer is correct
void AnatomyGame::updateScore(int& score, bool isCorrect) const {
    if (isCorrect) {
        score += SCORE_PER_QUESTION;
    }
}

// Pointer: read current item through a pointer
void AnatomyGame::showQuestionByPointer(const AnatomyItem* itemPtr, size_t qNum, size_t total) const {
    if (itemPtr == nullptr) {
        return;
    }
    cout << "\n----------------------------------------\n";
    cout << "Question " << qNum << " / " << total << "\n";
    cout << "Region: " << itemPtr->getRegion() << "\n";
    cout << "Anagram: " << scrambleWord(itemPtr->getWord()) << "\n";
    cout << "(Type 'skip' to skip, 'quit' to stop)\n";
}

// Load CSV or create default bank
void AnatomyGame::loadOrCreateCSV() {
    bankCount = 0;
    ifstream inFile(csvFilename);

    if (!inFile.is_open()) {
        ofstream outFile(csvFilename);
        outFile << "Term,Region\n";
        outFile << "Femur,lower limb\n";
        outFile << "Myocardium,thoracic cavity\n";
        outFile << "Clavicle,pectoral girdle\n";
        outFile << "Humerus,upper limb\n";
        outFile << "Sternum,axial skeleton\n";
        outFile << "Cerebellum,cranial cavity\n";
        outFile << "Patella,lower limb\n";
        outFile << "Diaphragm,thoracic cavity\n";
        outFile.close();
        inFile.open(csvFilename);
    }

    string line;
    bool isFirstLine = true;
    while (getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }
        if (isFirstLine && toLowerRecursive(line).find("term") != string::npos) {
            isFirstLine = false;
            continue;
        }
        isFirstLine = false;

        // Split comma manually instead of stringstream
        size_t commaPos = line.find(',');
        if (commaPos != string::npos && bankCount < MAX_BANK) {
            string term = line.substr(0, commaPos);
            string region = line.substr(commaPos + 1);
            if (!term.empty() && !region.empty()) {
                bank[bankCount].setItem(term, region);
                ++bankCount;
            }
        }
    }
    inFile.close();
}

void AnatomyGame::startQuiz() {
    if (bankCount == 0) {
        cout << "\nBank is empty. Please add words first.\n";
        return;
    }

    stats[0] = 0;
    stats[1] = 0;
    stats[2] = 0;

    // Copy bank into a fixed quiz array and shuffle with simple swaps
    array<AnatomyItem, MAX_BANK> quizPool;
    for (size_t i = 0; i < bankCount; ++i) {
        quizPool[i] = bank[i];
    }
    for (size_t i = 0; i < bankCount; ++i) {
        size_t j = static_cast<size_t>(rand()) % bankCount;
        AnatomyItem temp = quizPool[i];
        quizPool[i] = quizPool[j];
        quizPool[j] = temp;
    }

    int score = 0;
    cout << "\n=== Quiz Start (" << bankCount << " questions) ===\n";

    for (size_t i = 0; i < bankCount; ++i) {
        const AnatomyItem* currentPtr = &quizPool[i];
        showQuestionByPointer(currentPtr, i + 1, bankCount);

        string answer;
        cout << "Enter anatomy term: ";
        getline(cin, answer);

        string lowerAns = toLowerRecursive(answer);

        if (lowerAns == "quit" || lowerAns == "exit") {
            cout << "Quiz stopped early.\n";
            break;
        }
        if (lowerAns == "skip") {
            cout << "Skipped! Answer: " << currentPtr->getWord() << "\n";
            ++stats[2];
            continue;
        }

        if (*currentPtr == answer) {
            cout << "Correct!\n";
            updateScore(score, true);
            ++stats[0];
        } else {
            cout << "Wrong! Answer: " << currentPtr->getWord() << "\n";
            ++stats[1];
        }
    }

    int answered = stats[0] + stats[1] + stats[2];
    double accuracy = 0.0;
    if (answered > 0) {
        accuracy = 100.0 * static_cast<double>(stats[0]) / static_cast<double>(answered);
    }

    cout << "\n============== Summary ==============\n";
    cout << "Score: " << score << "\n";
    cout << "Correct: " << stats[0] << " | Wrong: " << stats[1] << " | Skipped: " << stats[2] << "\n";
    cout << fixed << setprecision(1) << "Accuracy: " << accuracy << "%\n";

    if (accuracy >= 80.0) {
        cout << "Comment: Great job!\n";
    } else if (accuracy >= 50.0) {
        cout << "Comment: Good effort, keep practicing!\n";
    } else {
        cout << "Comment: Review the regions and spelling again.\n";
    }
}

void AnatomyGame::addWordInteractive() {
    if (bankCount >= MAX_BANK) {
        cout << "\nBank is full.\n";
        return;
    }

    string term, region;
    cout << "\nEnter anatomy term: ";
    getline(cin, term);
    cout << "Enter region: ";
    getline(cin, region);

    if (term.empty() || region.empty()) {
        cout << "Term and region cannot be empty.\n";
        return;
    }

    ofstream outFile(csvFilename, ios::app);
    if (!outFile.is_open()) {
        cout << "Cannot open " << csvFilename << "\n";
        return;
    }

    outFile << term << "," << region << "\n";
    outFile.close();

    bank[bankCount].setItem(term, region);
    ++bankCount;
    cout << "Added to " << csvFilename << ".\n";
}

void AnatomyGame::displayAllWords() const {
    cout << "\n============== Word Bank (" << bankCount << ") ==============\n";
    cout << left << setw(22) << "Term" << " | Region\n";
    cout << "--------------------------------------------------\n";
    for (size_t i = 0; i < bankCount; ++i) {
        cout << bank[i] << "\n";
    }
}
