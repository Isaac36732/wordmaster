#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

struct Word {
    string word;
    string hint;
};

int main() {
    vector<Word> words = {
        {"computer", "An electronic machine used to process information"},
        {"keyboard", "You use this to type on a computer"},
        {"programming", "Writing instructions for a computer"},
        {"university", "A place where students pursue higher education"},
        {"engineer", "A person who designs and builds things"}
    };

    mt19937 rng(static_cast<unsigned>(time(nullptr)));

    int score = 0;
    const int totalRounds = 5;

    cout << "====================================\n";
    cout << "       WORD PUZZLE GAME\n";
    cout << "====================================\n";
    cout << "Unscramble the letters to find the word!\n\n";

    for (int round = 1; round <= totalRounds; round++) {

        // Pick a random word
        uniform_int_distribution<int> dist(0, words.size() - 1);
        Word current = words[dist(rng)];

        string scrambled = current.word;

        // Scramble the word
        shuffle(scrambled.begin(), scrambled.end(), rng);

        // Make sure it isn't accidentally unchanged
        while (scrambled == current.word && current.word.length() > 1) {
            shuffle(scrambled.begin(), scrambled.end(), rng);
        }

        cout << "Round " << round << " of " << totalRounds << "\n";
        cout << "Scrambled word: " << scrambled << "\n";

        cout << "Enter your answer (or type 'hint'): ";

        string answer;
        cin >> answer;

        if (answer == "hint") {
            cout << "Hint: " << current.hint << "\n";
            cout << "Your answer: ";
            cin >> answer;
        }

        if (answer == current.word) {
            cout << "Correct! 🎉\n";
            score += 10;
        }
        else {
            cout << "Wrong!\n";
            cout << "The correct word was: " << current.word << "\n";
        }

        cout << "Score: " << score << "\n";
        cout << "------------------------------------\n";
    }

    cout << "\n====================================\n";
    cout << "            GAME OVER\n";
    cout << "====================================\n";
    cout << "Final Score: " << score << "/" << totalRounds * 10 << "\n";

    if (score == totalRounds * 10)
        cout << "Perfect score! 🏆\n";
    else if (score >= 30)
        cout << "Great job! 🔥\n";
    else
        cout << "Keep practicing! 💪\n";

    return 0;
}