#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <algorithm>


// checks if valid and fills ? for next check
bool subchecker(std::string& key, std::string to_check) {
    if (key == to_check) {
        return true;
    }

    std::size_t minLen = std::min(key.size(), to_check.size());
    for (std::size_t i = 0; i < minLen; ++i) {
        if (key[i] != to_check[i]) {
            // wildcard
            if (to_check[i] == '?') {
                continue;
            }

            if (key[i] == '?') {
                key[i] = to_check[i];
            } else {
                return false;
            }
        }
    }
    return true;
}


int partone() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    int cost = 0;
    // outer line loop part 1 uses lines
    // cline is line index (1 based)
    int cline = 1;
    std::string line;
    while (std::getline(inputfile, line)) {
        // count unique excluding ?
        std::unordered_set<char> unique(line.begin(), line.end());
        int min_window = unique.size();

        if (unique.count('?')) {
            min_window -= 1;
        }

        // trivial case all ? or 1 unique
        if (min_window <= 1) {
            cost += 1;
            cline++;
            continue;
        }

        // test loop
        bool unsolved = true;

        while (unsolved) {
            bool valid = true;
            std::string key = line.substr(0, min_window);
            // if fully good yay
            for (std::size_t i = min_window; i < line.size(); i+=min_window) {
                std::string substring = line.substr(i, min_window);

                // invalid needs bigger window
                if (!subchecker(key, substring)) {
                    valid = false;
                    min_window++;
                    break;
                }
            }

            // A failed check retries with the larger window. `key` is rebuilt
            // at the top of the loop for each attempt.
            if (valid) {
                unsolved = false;
            }
        }
        cline++;
        cost += min_window;

    }

    std::cout << cost;
    inputfile.close();
    return 0;
}


int parttwo() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    int cost = 0;
    // outer line loop part 1 uses lines
    // cline is line index (1 based)
    std::string line;
    std::string all;

    while (inputfile >> line) {
        all += line;
    }

    // count unique excluding ?
    std::unordered_set<char> unique(all.begin(), all.end());
    int min_window = unique.size();

    if (unique.count('?')) {
        min_window -= 1;
    }

    // trivial case all ? or 1 unique
    if (min_window <= 1) {
        cost += 1;
        std::cout << 1;
        return 0;
    }

    // test loop
    bool unsolved = true;

    while (unsolved) {
        bool valid = true;
        std::string key = all.substr(0, min_window);
        // if fully good yay
        for (std::size_t i = min_window; i < all.size(); i+=min_window) {
            std::string substring = all.substr(i, min_window);

            // invalid needs bigger window
            if (!subchecker(key, substring)) {
                valid = false;
                min_window++;
                break;
            }
        }

        // A failed check retries with the larger window. `key` is rebuilt
        // at the top of the loop for each attempt.
        if (valid) {
            unsolved = false;
        }
    }
    cost += min_window;

    std::cout << cost;
    return 0;
}


int main() {
    partone();
    std::cout << '\n';
    parttwo();
    
    return 0;
}
