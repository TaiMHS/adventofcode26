#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <utility>

int main() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    std::string number;
    std::unordered_map<int, int> hashmap;

    // Put in hashmap
    while(inputfile >> number) {
        hashmap[std::stoi(number)] += 1;
    }

    using pear = std::pair<int, int>;
    std::priority_queue<pear, std::vector<pear>, std::greater<pear>> minheap;
    std::priority_queue<pear, std::vector<pear>, std::less<pear>> maxheap;

    // Push into minheap of 3, pop the top since its the min
    // vice versa for maxheap of 3
    for (const auto& [value, freq] : hashmap) {
        // Didn't know they're flipped order when comparing
        minheap.push({freq, value});
        maxheap.push({freq, value});

        if (minheap.size() > 3) {
            minheap.pop();
        }

        if (maxheap.size() > 3) {
            maxheap.pop();
        }
    }

    int minvalue = 1;
    int maxvalue = 1;

    // Multiply keys, pop to get other keys
    for (int x = 0; x < 3; x++) {
        minvalue *= minheap.top().second;
        minheap.pop();
        maxvalue *= maxheap.top().second;
        maxheap.pop();
    }

    std::cout << "minheap multiplied: " << minvalue << "\n";
    std::cout << "maxheap multiplied: " << maxvalue << "\n";

    return 0;
}