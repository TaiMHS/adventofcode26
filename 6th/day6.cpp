#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <utility>
#include <vector>
#include <limits>

int main() {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    // nodes -> find degree
    // mapped_nodes -> nodes
    std::unordered_map<int, int> nodes;
    std::unordered_map<int, std::vector<int>> mapped_nodes;

    // finds the node degree
    // we're looking for node degree 2 as corners
    // since we have a full square shape
    std::string line;
    while (std::getline(inputfile, line)) {
        std::stringstream ss(line);
        
        std::string number;
        std::getline(ss, number, '-');
        int a = std::stoi(number);

        int counter = 0;
        while (std::getline(ss, number, ',')) {
            counter += 1;
            // number connects back to node 'a'
            nodes[std::stoi(number)] += 1;

            // connect them
            mapped_nodes[a].push_back(std::stoi(number));
            mapped_nodes[std::stoi(number)].push_back(a);
        }

        nodes[a] += counter;
    }

    // bfs to find minimum distance to corners
    std::queue<int> q;
    std::unordered_set<int> found;
    std::unordered_map<int, int> max_dist;

    // find corners w/ mode, try corners
    std::vector<int> corners;
    for (const auto& [node, mode] : nodes) {
        if (mode == 2) {
            corners.push_back(node);
        }
    }

    for (const auto& corner : corners) {
        q = {};
        found = {};
        q.push(corner);
        int dist_to_corner = 1;
        
        // until queue empty
        while(q.size() != 0) {
            // grab neighbors, add to queue if not found
            std::vector<int> neighbors = mapped_nodes[q.front()];
            for (const int& neighbor : neighbors) {
                if (max_dist[neighbor] < dist_to_corner) {
                    max_dist[neighbor] = dist_to_corner;
                }

                if (!found.count(neighbor)) {
                    q.push(neighbor);
                }
            }

            // add to found
            found.insert(neighbors.begin(), neighbors.end());

            q.pop();
            ++dist_to_corner;
        }

    }

    int min_node = -1;
    int min_val = std::numeric_limits<int>::max();
    for (const auto& [node, dist] : max_dist) {
        if (dist < min_val) {
            min_val = dist;
            min_node = node;
        }
    }

    std::cout << min_node;
    return 0;
}
