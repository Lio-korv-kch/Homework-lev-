#include <iostream>
#include <string>
#include "UnordredMap.hpp"

using namespace std;

int main() {
    string text;
    getline(cin, text);

    Unordred_map<string, int> wordCount;
    vector<string> uniqueWords;
    string currentWord = "";

    for (long long i = 0; i <= text.length(); ++i) {
        if (i == text.length() || text[i] == ' ') {
            if (!currentWord.empty()) {
                transform(currentWord.begin(), currentWord.end(), currentWord.begin(), ::tolower);
                if (wordCount.contains(currentWord)) {
                    wordCount.update(currentWord, wordCount.get(currentWord) + 1);
                } else {
                    wordCount.insert(currentWord, 1);
                    uniqueWords.push_back(currentWord);
                }
                currentWord.clear();
            }
        } else {
            currentWord += text[i];
        }
    }

    cout << "\nWord frequency:\n";
    for (const string& word : uniqueWords) {
        cout << word << ": " << wordCount.get(word) << "\n";
    }
}
