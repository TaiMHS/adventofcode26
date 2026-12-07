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

bool nodemapper(std::unordered_map<int, int>& nodes, std::unordered_map<int,
                std::vector<int>>& mapped_nodes) {

    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return false;
    }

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

    inputfile.close();
    return true;
}

// maps distance to other nodes from start node
std::unordered_map<int, int> bfs(
    int start,
    const std::unordered_map<int, std::vector<int>>& mapped_nodes)
{
    std::unordered_map<int, int> dist;
    std::queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        auto it = mapped_nodes.find(cur);
        if (it == mapped_nodes.end()) continue;

        for (int nb : it->second) {
            if (!dist.count(nb)) {
                dist[nb] = dist[cur] + 1;
                q.push(nb);
            }
        }
    }
    return dist;
}

int partone(std::unordered_map<int, std::unordered_map<int, int>>& corner_dist) {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    // nodes -> find degree
    // mapped_nodes -> nodes
    std::unordered_map<int, int> nodes;
    std::unordered_map<int, std::vector<int>> mapped_nodes;

    nodemapper(nodes, mapped_nodes);

    std::vector<int> corners;
    for (const auto& [node, degree] : nodes) {
        if (degree == 2) corners.push_back(node);
    }

    // one distance map per corner (keep these for part 2)
    // corner_dist;
    std::unordered_map<int, int> max_dist;

    // bfs corner to find distance
    for (int corner : corners) {
        corner_dist[corner] = bfs(corner, mapped_nodes);

        for (const auto& [node, d] : corner_dist[corner]) {
            if (d > max_dist[node]) max_dist[node] = d;
        }
    }

    // center = node whose farthest corner is closest
    int center = -1;
    int best = std::numeric_limits<int>::max();
    for (const auto& [node, d] : max_dist) {
        if (d < best) {
            best = d;
            center = node;
        }
    }

    // std::cout << center << "\n";
    // std::cout << corners.size() << "\n";
    // for (int c : corners)
    //     std::cout << c << ": "<< corner_dist[455][c] << "\n"; 
        
    return 0;
}

struct Vec {int x, y;};

struct Mat { int a, b, c, d; };

bool solve(Vec d2, Vec d3, Vec D2, Vec D3, Mat& M) {
    int det = d2.x * d3.y - d3.x * d2.y;
    if (det == 0) return false;   // d2 and d3 are parallel, can't solve

    int n00 = D2.x * d3.y - D3.x * d2.y;
    int n01 = D3.x * d2.x - D2.x * d3.x;
    int n10 = D2.y * d3.y - D3.y * d2.y;
    int n11 = D3.y * d2.x - D2.y * d3.x;

    // each numerator must divide evenly, or the data doesn't fit
    if (n00 % det || n01 % det || n10 % det || n11 % det) return false;

    M = { n00 / det, n01 / det, n10 / det, n11 / det };
    return true;
}

Vec coord_solver(int a, int b, int node, int N,
                 std::unordered_map<int, std::unordered_map<int, int>> corner_dist) {
    int r = (corner_dist[node][a] + corner_dist[node][b] - (N-1)) / 2;
    int c = (corner_dist[node][a] - corner_dist[node][b] + (N-1)) / 2;
    
    return {r, c};
}

Vec apply(int a, int b, int c, int d, Vec v) {
    return { a * v.x + b * v.y, c * v.x + d * v.y };
}

int parttwo(std::unordered_map<int, std::unordered_map<int, int>> corner_dist) {
    // find distance to 
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return -1;
    }

    // nodes -> find degree
    // mapped_nodes -> nodes
    std::unordered_map<int, int> nodes;
    std::unordered_map<int, std::vector<int>> mapped_nodes;

    nodemapper(nodes, mapped_nodes);

    // 455 -> 1284 adjacent corners for my input

    int N = 41;
    int a = 455;
    int b = 1284;

    // ids 1,2,3
    for (int x = 1; x <= 3; x++) {
        corner_dist[x] = bfs(x, mapped_nodes);
    }

    corner_dist[2026] = bfs(2026, mapped_nodes);

    /*
    The light with ID 1 goes at coordinates 47,30.
    The light with ID 2 goes at coordinates 29,59.
    The light with ID 3 goes at coordinates 56,35.
    */

    // cornermap is distance to corner given corner id
    Vec i1 = coord_solver(a, b, 1, N, corner_dist);
    Vec i2 = coord_solver(a, b, 2, N, corner_dist);
    Vec i3 = coord_solver(a, b, 3, N, corner_dist);
    Vec i2026 = coord_solver(a, b, 2026, N, corner_dist);

    // local offsets
    Vec l2 = {i2.x - i1.x, i2.y - i1.y};
    Vec l3 = {i3.x - i1.x, i3.y - i1.y};
    // real offsets
    Vec R2 = {29 - 47, 59 - 30};
    Vec R3 = {56 - 47, 35 - 30};

    Mat M;
    if (solve(l2, l3, R2, R3, M)) {
        Vec off = {i2026.x - i1.x, i2026.y - i1.y};
        Vec t = apply(M.a, M.b, M.c, M.d, off);

        // since the framing is based off of i1, add its coords
        std::cout << 47 + t.x << "," << 30 + t.y << "\n";
    }

    return 0;
}

int main() {
    std::unordered_map<int, std::unordered_map<int, int>> corner_dist;
    partone(corner_dist);
    // std::cout << '\n';
    parttwo(corner_dist);
    return 0;
}
