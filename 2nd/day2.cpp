#include <fstream>
#include <string>
#include <iostream>
#include <unordered_map>
#include <array>

class color {
private:

public:
    // map to value dist
    std::unordered_map<char,int> colormap;
    
    // for counting
    std::vector<int> count;

    color() {
        colormap['r'] = 1;
        colormap['o'] = 2;
        colormap['y'] = 3;
        colormap['g'] = 4;
        colormap['b'] = 5;
        colormap['v'] = 6;
    
        for (int x = 0; x < 6; x++) {
            count.push_back(0);
        }
    
    }
    
};

// figures out next consecutive or wrapping back around
int next_wrap(int a, int b) {
    if (a >= b) {
        return 6 - a + b;
    }
    else {
        return b - a;
    }
}


int partone() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    std::unordered_map<char,int> colormap = color().colormap;

    char ch;
    char prev = 'r';
    int64_t dist = 0;

    // Consume ascending
    // Calculate the wrap around and equal case
    while (inputfile >> ch) {
        dist += next_wrap(colormap[prev], colormap[ch]);

        prev = ch;
    }

    std::cout << dist << " : part1\n";
    inputfile.close();
    return 0;
}

int parttwo() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    color col = color();
    char ch;
    int dist = 0;
    // count then rearrange
    // always do r first if possible, then do greatest to least
    while (inputfile >> ch) {
        col.count[col.colormap[ch] - 1] += 1;
    }

    int last = 1;
    // r first
    if (col.count[0] > 0) {
        dist += (col.count[0]) * 6;
    }

    // others
    for (int x = 5; x > 0; x--) {
        if (col.count[x] == 0) {
            continue;
        }
    
        dist += next_wrap(last, x + 1);
        dist += (col.count[x] - 1) * 6;

        last = x + 1;
    }
    
    
    std::cout << dist << " : part2\n";
    inputfile.close();
    return 0;
}

int main() {
    partone();
    parttwo();
    return 0;
}