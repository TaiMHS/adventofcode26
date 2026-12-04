#include <iostream>
#include <fstream>
#include <set>
#include <cstdint>

// no goofy types
// pack the coords into one value
uint32_t pack(int x, int y) {
    return (static_cast<uint32_t>(static_cast<uint16_t>(x)) << 16) |
            static_cast<uint16_t>(y);
}

// unpack the coords
std::pair<int, int> unpack(uint32_t key) {
    int x = static_cast<int>(key >> 16);
    int y = static_cast<int>(static_cast<uint16_t>(key));
    return {x, y};
}

struct pairs {
    std::pair<int, int> a;
    std::pair<int, int> b;
};

// rotate 90 deg
bool rotate(pairs p, pairs& result) {
    float mx = (p.a.first + p.b.first);
    float my = (p.a.second + p.b.second);
    
    float dx = (p.a.first - p.b.first);
    float dy = (p.a.second - p.b.second);

    int ax = mx - dy;
    int ay = my + dx;
    int bx = mx + dy;
    int by = my - dx;

    // not on grid check (decimal)
    if (ax % 2 != 0 || ay % 2 != 0 ||
        bx % 2 != 0 || by % 2 != 0) {
        return false;
    }



    result = {{ax / 2, ay / 2}, {bx / 2, by / 2}};
    return true;
}

int main() {
    std::ifstream inputfile("input.txt");
    int gridsize = 141; // 140 for indexing

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }


    std::set<uint32_t> coords;

    char spot;
    // so I know it's a new line
    inputfile >> std::noskipws;
    
    int y = 0;
    int x = 0;
    while (inputfile >> spot) {
        if (spot == '#') {
            coords.insert(pack(x, y));
        }
        if (spot == '\n') {
            y++;
            continue;
        }
        x++;
        x %= gridsize;
    }

    // check
    float squares = 0.0;
    for (auto it1 = coords.begin(); it1 != coords.end(); ++it1) {
        std::pair<int, int> a = unpack(*it1);
        for (auto it2 = std::next(it1); it2 != coords.end(); ++it2) {
            std::pair<int, int> b = unpack(*it2);

            // for part 1
            // for gridded squares, must slope 1

            // if (b.first - a.first != b.second - a.second) {
            //     continue;
            // }
            
            // for part 1 ^


            // for part 2
            // a x,y < b x,y

            if (std::pair{b.first, b.second} < std::pair{a.first, a.second})
                continue;
            
            // for part 2 ^

            pairs i = {a, b};
            pairs p = {};
            if (!rotate(i, p)) {
                continue;
            }
            
            // if the rotated diagonal exists (makes square)
            if (coords.count(pack(p.a.first, p.a.second)) && 
                coords.count(pack(p.b.first, p.b.second))) {
                squares += 1;
            }
        }
    }

    // part 2
    if (true) {
        squares /= 2;
    }

    std::cout << squares;
    return 0;
}