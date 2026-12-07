#include <iostream>
#include <exception>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <utility>
#include <vector>

// if solved, change relation to AT
enum class Relation {
    NA = -1,
    AT,
    FROM,
    BETWEEN,
};


// relationship of node a to others,
// also modified to contain the exact location in future

// a = node referring to
// b = 1st node for b/w
// c = 2nd node for b/w
// r = type of relation
struct Relationship
{
    std::string b;
    std::string c;
    short x;
    short y;
    Relation r;
};

struct Node {
    std::vector<std::string> in;
    std::vector<std::string> out;
};

// processes input file
bool input_process(std::unordered_map<std::string, Relationship>& info) {
    std::ifstream inputfile("test.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return false;
    }
    std::string line;
    while (std::getline(inputfile, line)) {
        if (line.empty()) continue;

        std::istringstream row(line);
        Relationship relationship{};
        std::string is_word;
        std::string relation_word;

        std::string a;
        if (!(row >> a >> is_word >> relation_word) || is_word != "is") {
            std::cerr << "Invalid input line: " << line << '\n';
            return false;
        }

        if (relation_word == "at") {
            std::string coordinates;
            if (!(row >> coordinates)) {
                std::cerr << "Missing coordinates in input line: " << line << '\n';
                return false;
            }

            const std::size_t comma = coordinates.find(',');
            if (comma == std::string::npos) {
                std::cerr << "Invalid coordinates in input line: " << line << '\n';
                return false;
            }

            try {
                relationship.x = static_cast<short>(std::stoi(coordinates.substr(0, comma)));
                relationship.y = static_cast<short>(std::stoi(coordinates.substr(comma + 1)));
            } catch (const std::exception&) {
                std::cerr << "Invalid coordinates in input line: " << line << '\n';
                return false;
            }
            relationship.r = Relation::AT;
        } else if (relation_word == "between") {
            std::string and_word;
            if (!(row >> relationship.b >> and_word >> relationship.c) || and_word != "and") {
                std::cerr << "Invalid between relationship in input line: " << line << '\n';
                return false;
            }
            relationship.r = Relation::BETWEEN;
        } else {
            // The remaining form is "<offset> from <node>".
            std::string from_word;
            std::string offset = relation_word;
            if (!(row >> from_word >> relationship.b) || from_word != "from") {
                std::cerr << "Invalid offset relationship in input line: " << line << '\n';
                return false;
            }

            const std::size_t comma = offset.find(',');
            if (comma == std::string::npos) {
                std::cerr << "Invalid offset in input line: " << line << '\n';
                return false;
            }

            try {
                relationship.x = static_cast<short>(std::stoi(offset.substr(0, comma)));
                relationship.y = static_cast<short>(std::stoi(offset.substr(comma + 1)));
            } catch (const std::exception&) {
                std::cerr << "Invalid offset in input line: " << line << '\n';
                return false;
            }
            relationship.r = Relation::FROM;
        }

        info[a] = std::move(relationship);
    }

    inputfile.close();
    return true;
}

// from info, processes into network
bool network_process(std::unordered_map<std::string, Node>& network,
                     const std::unordered_map<std::string, Relationship>& info) {
    // Create every named node first so references can be connected regardless
    // of the order in which they appear in the input.
    for (const auto& [a, relationship] : info) {
        network.try_emplace(a);
        if (relationship.r == Relation::FROM || relationship.r == Relation::BETWEEN) {
            network.try_emplace(relationship.b);
        }
        if (relationship.r == Relation::BETWEEN) {
            network.try_emplace(relationship.c);
        }
    }

    auto add_unique = [](std::vector<std::string>& names, const std::string& name) {
        for (const std::string& existing : names) {
            if (existing == name) return;
        }
        names.push_back(name);
    };

    for (const auto& [a, relationship] : info) {
        if (relationship.r == Relation::FROM) {
            add_unique(network[a].in, relationship.b);
            add_unique(network[relationship.b].out, a);
        } else if (relationship.r == Relation::BETWEEN) {
            add_unique(network[a].in, relationship.b);
            add_unique(network[a].in, relationship.c);
            add_unique(network[relationship.b].out, a);
            add_unique(network[relationship.c].out, a);
        }
    }
    
    return true;
}

// probably just kahn's algorithm
int partone() {
    std::unordered_map<std::string, Relationship> info;
    input_process(info);
    std::unordered_map<std::string, Node> network;
    network_process(network, info);

    return 0;
}


int main() {
    partone();


    return 0;
}
