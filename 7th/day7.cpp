#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// Summary of solution:
// some relationships can be described in both direcitons...
// you can describe the relationships in an R x N matrix  (last two columns is x/y)
// R = the input relationships encoded in matrix, N is all the names
// gaussian-jordan elimination resolves the values regardless of instruction order

// The initial solution for part 1 can be done with kahn's algorithm 
// since relationships are in one direction.
// Then, queue and resolve each instructions

struct Stmt {
    // The statement's subject is `a`; b/c are referenced names when needed.
    enum Kind { AT, FROM, BETWEEN } kind;
    std::string a, b, c;
    // AT coordinates or the x/y offset used by FROM.
    double x = 0, y = 0;
};

// Parse a coordinate pair such as "-22,+133" or "16420,16554".
static bool parse_pair(const std::string& s, double& x, double& y) {
    auto comma = s.find(',');
    if (comma == std::string::npos) return false;
    try {
        x = std::stoi(s.substr(0, comma));   // stoi accepts "+59" and "-22"
        y = std::stoi(s.substr(comma + 1));
    } catch (...) { return false; }
    return true;
}

// Read each input line and convert it into a structured statement.
static bool read_input(const std::string& path, std::vector<Stmt>& out) {
    std::ifstream f(path);
    if (!f) { std::cerr << "can't open " << path << '\n'; return false; }
    std::string line;
    while (std::getline(f, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (line.empty()) continue;

        std::istringstream row(line);
        Stmt s;
        std::string is, word;
        if (!(row >> s.a >> is >> word) || is != "is") {
            std::cerr << "bad line: " << line << '\n'; return false;
        }
        if (word == "at") {
            std::string xy;
            if (!(row >> xy) || !parse_pair(xy, s.x, s.y)) { std::cerr << "bad line: " << line << '\n'; return false; }
            s.kind = Stmt::AT;
        } else if (word == "between") {
            std::string andw;
            if (!(row >> s.b >> andw >> s.c) || andw != "and") { std::cerr << "bad line: " << line << '\n'; return false; }
            s.kind = Stmt::BETWEEN;
        } else {
            std::string fromw;
            if (!parse_pair(word, s.x, s.y) || !(row >> fromw >> s.b) || fromw != "from") {
                std::cerr << "bad line: " << line << '\n'; return false;
            }
            s.kind = Stmt::FROM;
        }
        out.push_back(std::move(s));
    }
    return true;
}

int main() {
    std::vector<Stmt> stmts;
    if (!read_input("input.txt", stmts)) return 1;

    // Assign each distinct name a column index, so every name becomes an
    // unknown coordinate in the equation system.
    std::unordered_map<std::string, int> id;
    auto get = [&](const std::string& n) {
        return id.try_emplace(n, (int)id.size()).first->second;
    };
    for (auto& s : stmts) {
        get(s.a);
        if (s.kind != Stmt::AT) get(s.b);
        if (s.kind == Stmt::BETWEEN) get(s.c);
    }
    const int n = (int)id.size();
    const int rows = (int)stmts.size();

    // Each input statement contributes one row; repeated statements are kept
    // as separate constraints (for example, equal offsets from two bases can
    // imply those bases are synonymous). Columns 0..n-1 are name
    // coefficients; the final two columns hold the x and y right-hand sides.
    // Both coordinates use the same coefficients, so they can be eliminated
    // together in this augmented matrix.
    std::vector<std::vector<double>> M(rows, std::vector<double>(n + 2, 0.0));
    for (int i = 0; i < rows; ++i) {
        const Stmt& s = stmts[i];
        auto& r = M[i];
        if (s.kind == Stmt::AT) {
            // a = (x,y)
            r[id[s.a]] += 1;  r[n] = s.x;  r[n + 1] = s.y;
        } else if (s.kind == Stmt::FROM) {
            // a = b + (x,y), rearranged as a - b = (x,y).
            r[id[s.a]] += 1;  r[id[s.b]] -= 1;  r[n] = s.x;  r[n + 1] = s.y;
        } else {
            // a is the midpoint of b and c: 2a - b - c = (0,0).
            r[id[s.a]] += 2;  r[id[s.b]] -= 1;  r[id[s.c]] -= 1;
        }
    }

    // Gauss-Jordan elimination reduces the equations and can solve in either
    // direction. For example, a FROM equation can determine b from a, and a
    // BETWEEN equation can determine an endpoint from the midpoint and other
    // endpoint. Partial pivoting chooses a numerically safer row to divide by.
    const double EPS = 1e-9;
    std::vector<int> pivotRow(n, -1);
    int r = 0;
    for (int c = 0; c < n && r < rows; ++c) {
        // Find the largest available coefficient in this column.
        int best = r;
        for (int i = r + 1; i < rows; ++i)
            if (std::fabs(M[i][c]) > std::fabs(M[best][c])) best = i;
        if (std::fabs(M[best][c]) < EPS) continue;
        std::swap(M[r], M[best]);

        // Normalize the pivot row so its pivot coefficient becomes 1.
        double p = M[r][c];
        for (int k = c; k < n + 2; ++k) M[r][k] /= p;

        // Eliminate this variable from every other row. Doing this for both
        // RHS columns solves x and y using the same row operations.
        for (int i = 0; i < rows; ++i) {
            if (i == r) continue;
            double f = M[i][c];
            if (std::fabs(f) < 1e-12) continue;
            for (int k = c; k < n + 2; ++k) M[i][k] -= f * M[r][k];
        }
        pivotRow[c] = r++;
    }

    // A zero-coefficient row with a nonzero RHS means the input constraints
    // contradict each other. Check both coordinate systems.
    for (int i = r; i < rows; ++i)
        if (std::fabs(M[i][n]) > 1e-6 || std::fabs(M[i][n + 1]) > 1e-6)
            std::cerr << "warning: inconsistent equations\n";

    // A variable has a unique coordinate only when its pivot row contains no
    // other free variables. Otherwise the available equations underdetermine it.
    auto report = [&](const std::string& name) {
        auto it = id.find(name);
        if (it == id.end()) { std::cout << name << ": not in input\n"; return; }
        int c = it->second, pr = pivotRow[c];
        bool determined = pr >= 0;
        if (determined)
            for (int j = 0; j < n; ++j)
                if (j != c && std::fabs(M[pr][j]) > EPS) { determined = false; break; }
        if (!determined) { std::cout << name << ": underdetermined\n"; return; }
        double x = M[pr][n], y = M[pr][n + 1];
        std::cout << name << ": " << x << "," << y << '\n';
        if (std::fabs(x - std::round(x)) > 1e-6 || std::fabs(y - std::round(y)) > 1e-6)
            std::cout << "  (non-integer, check the input)\n";
    };

    report("X");
}

// Original Kahn implementation, retained for reference; the equation solver
// above is the active approach because it can propagate constraints backward.
struct Node {
    std::vector<std::string> in;
    std::vector<std::string> out;
};

bool kahn_original(std::unordered_map<std::string, Node>& network,
                   std::queue<std::string>& schedule) {
    std::unordered_map<std::string, int> holding_place;
    std::vector<std::string> to_reduce;
    std::vector<std::string> to_remove;

    for (const auto& [name, properties] : network) {
        holding_place[name] = static_cast<int>(properties.in.size());
    }

    while (!holding_place.empty()) {
        for (const auto& [name, indegree] : holding_place) {
            if (indegree == 0) {
                for (const auto& dependent : network[name].out) {
                    to_reduce.push_back(dependent);
                }
                schedule.push(name);
                to_remove.push_back(name);
            }
        }

        // Completing these nodes removes their outgoing dependencies.
        for (const auto& name : to_reduce) {
            --holding_place[name];
        }
        for (const auto& name : to_remove) {
            holding_place.erase(name);
        }

        to_reduce.clear();
        to_remove.clear();
    }

    return true;
}

// First part of day7 could be solved by kahns
