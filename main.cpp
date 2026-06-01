#include <iostream>
#include <fstream>      // For file handling
#include <string>
#include <unordered_set> // Fast container for the dictionary
#include <sstream>      // For splitting sentences into words
#include <algorithm>    // For transforming text (lowercasing)

using namespace std;

// Function to convert a word to lowercase
string toLowerCase(string word) {
    transform(word.begin(), word.end(), word.begin(), ::tolower);
    return word;
}

// Function to remove punctuation from a word (e.g., "hello!" -> "hello")
string cleanWord(string word) {
    string cleaned = "";
    for (char c : word) {
        if (!ispunct(c)) {
            cleaned += c;
        }
    }
    return cleaned;
}

// Function to load the dictionary file into memory
unordered_set<string> loadDictionary(const string& filename) {
    unordered_set<string> dictionary;
    ifstream file(filename);
    string word;

    if (file.is_open()) {
        while (file >> word) {
            dictionary.insert(toLowerCase(word));
        }
        file.close();
        cout << "Dictionary loaded successfully!" << endl;
    } else {
        cout << "Error: Could not open dictionary file (" << filename << ")" << endl;
    }
    return dictionary;
}

int main() {
    // 1. Load the dictionary
    // Make sure you have a file named "dictionary.txt" in the same folder
    unordered_set<string> dictionary = loadDictionary("dictionary.txt");

    if (dictionary.empty()) {
        cout << "Dictionary is empty. Please create 'dictionary.txt' with words inside." << endl;
        return 1;
    }

    // 2. Get user input
    cout << "\n--- Simple Spell Checker ---" << endl;
    cout << "Enter a sentence to check: ";
    string inputLine;
    getline(cin, inputLine);

    // 3. Process the input
    stringstream ss(inputLine);
    string word;
    
    cout << "\nMisspelled words:" << endl;
    bool foundError = false;

    while (ss >> word) {
        string original = word; // Keep original for display
        string clean = cleanWord(toLowerCase(word)); // Process for checking

        if (!clean.empty() && dictionary.find(clean) == dictionary.end()) {
            cout << " -> " << original << endl;
            foundError = true;
        }
    }

    if (!foundError) {
        cout << "No spelling errors found!" << endl;
    }

    return 0;
}
