#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <map>

using namespace std;

vector<string> splitWords(const string& s) {
    vector<string> words;
    stringstream ss(s);
    string word;
    while (ss >> word) {
        words.push_back(word);
    }
    return words;
} 

string findLongest(const vector<string>& words) {
    if (words.empty()) return "";
    string longest = words[0];
    for (const string& w : words) {
        if (w.length() > longest.length()) {
            longest = w;
        }
    }
    return longest;
}

void sortAlphabetical(vector<string>& words) {
    sort(words.begin(), words.end());
}

void printReverse(const vector<string>& words) {
    for (int i = (int)words.size() - 1; i >= 0; --i) {
        cout << words[i] << (i > 0 ? " " : "");
    }
    cout << "\n";
}

void printTopFrequent(const vector<string>& words) {
    map<string, int> freq;
    for (const string& w : words) {
        freq[w]++;
    }

    vector<pair<string, int>> items(freq.begin(), freq.end());

    sort(items.begin(), items.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    cout << "Top-3 frequent:\n";
    int limit = min((int)items.size(), 3);
    for (int i = 0; i < limit; ++i) {
        cout << items[i].first << ": " << items[i].second << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Enter text: ";
    string text;
    getline(cin, text);

    vector<string> words = splitWords(text);

    cout << "\nWords count: " << words.size() << "\n";

    if (words.empty()) {
        cout << "Longest word: \n";
        cout << "Sorted: \n";
        cout << "Reverse: \n\n";
        cout << "Top-3 frequent:\n";
        return 0;
    }

    cout << "Longest word: " << findLongest(words) << "\n";
    
    sortAlphabetical(words);

    cout << "Sorted: ";
    for (size_t i = 0; i < words.size(); ++i) {
        cout << words[i] << (i + 1 < words.size() ? " " : "");
    }
    cout << "\n";

    cout << "Reverse: ";
    printReverse(words);
    cout << "\n";

    printTopFrequent(words);

    return 0;
}