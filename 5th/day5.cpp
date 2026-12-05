#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>

// fun goal: we have one hard-coded input, but implementation will
// pretend like we have to process any arbitrary input
enum Special {
    BACK,
    DIVIDE,
    MULTIPLY,
    SWAP,
    OCT,
    VALUE
};

struct Button
{
    int a = -1;
    int b = -1;
    Special s;
};

void octalize(int& display) {
    int octalInt = 0;
    int place = 1;

    while (display > 0) {
        octalInt += (display % 8) * place;
        display /= 8;
        place *= 10;
    }

    display = octalInt;
    return;
}

// assumes less than 10 buttons ;-;
bool encode(std::unordered_map<int, Button>& buttons) {
    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) {
        std::cout << "didn't work pookie\n";
        return false;
    }

    std::string str;
    std::string line;

    // get rid of whitespace
    while (std::getline(inputfile, line, ' ')) {
        str += line;
    }
    // encode
    int button_encode = 1;
    std::stringstream ss(str);

    while (std::getline(ss, line, ']')) {
        line.erase(0, 1);
        Button b;
        
        if (line >= "0" && line <= "9" && line.size() == 1) {
            b.a = int(line[0] - '0');
            b.s = Special::VALUE;
            buttons[button_encode] = b;
        }
        else if (line[0] == '*') {
            b.a = int(line[1] - '0');
            b.s = Special::MULTIPLY;
            buttons[button_encode] = b;
        }
        else if (line[0] == '/') {
            b.a = int(line[1] - '0');
            b.s = Special::DIVIDE;
            buttons[button_encode] = b;
        }
        else if (line.find('>') != std::string::npos) {
            b.a = int(line[0] - '0');
            b.b = int(line[3] - '0');
            b.s = Special::SWAP;
            
            buttons[button_encode] = b;
        }
        else if (line == "bksp") {
            b.s = Special::BACK;
            buttons[button_encode] = b;
        }
        else if (line == "oct") {
            b.s = Special::OCT;
            buttons[button_encode] = b;
        }
        ++button_encode;
    }
    return 0;
}

// one button processor
bool process(Button b, int& display) {
    std::string temp = std::to_string(display);
    switch (b.s)
    {
        case Special::BACK:
            // same as remove last digit or set to 0
            // if one digit
            display /= 10;
            break;
        
        case Special::DIVIDE:
            display /= b.a;
            break;

        case Special::MULTIPLY:
            display *= b.a;
            break;
        
        case Special::OCT:
            octalize(display);
            break;
        
        case Special::SWAP:
            for (char& ch : temp) {
                if ((ch - '0') == b.a) {
                    ch = b.b + '0';
                }
            }

            display = std::stoi(temp);
            break;
        
        case Special::VALUE:
            display *= 10;
            display += b.a;
            break;



        default:
            return false;
    }
    return true;
}

void partone(std::unordered_map<int, Button>& buttons) {
    int max_inputs = 3;

    // dynamic prog.
    // specific button mapped to incrementing int values
    std::unordered_map<int, int> half_solved;
    // pruning 
    std::unordered_set<int> found_values;
    found_values.insert(0);

    int display = 0;
    int input = 0;

    // 1 case
    for (const auto& [idx, button] : buttons) {
        input = idx;
        // here, intuitively starts at display = 0
        display = 0;
        process(button, display);

        // if not found
        if (!found_values.count(display)) {
            found_values.insert(display);
            half_solved[input] = display;
        }
    }

    // >= 2 case
    int num_inputs = 0;

    while (num_inputs < max_inputs - 1) {
        std::vector<std::pair<int, int>> new_inputs;
        for (const auto& [i, d] : half_solved) {
            // look at newer input combos
            if (i < std::pow(10, num_inputs)) {
                continue;
            }
            
            for (const auto& [idx, button] : buttons) {
                input = i * 10 + idx;
                int temp = d;
                display = temp;
                process(button, display);

                if (display >= 10000) {
                    continue;
                }

                if (!found_values.count(display)) {
                    found_values.insert(display);
                    new_inputs.emplace_back(input, display);
                }
            }
        }

        half_solved.insert(new_inputs.begin(), new_inputs.end());
        ++num_inputs;
    }
    
    int answer = 0;
    // compile results
    for (const int& v : found_values) {
        answer += v;
    }

    std::cout << answer;
    return;
}

void parttwo(std::unordered_map<int, Button>& buttons) {
    std::unordered_set<int> found_values;
    found_values.insert(0);

    std::queue<int> to_try;
    to_try.push(0);

    while (!to_try.empty()) {
        int temp = to_try.front();
        to_try.pop();
        for (const auto& [i, b] : buttons) {
            int display = temp;
            process(b, display);

            if (display >= 10000 || found_values.count(display)) {
                continue;
            }
            else {
                found_values.insert(display);
                to_try.push(display);
            }

        }
    }
    
    int answer = 0;
    // compile results
    for (const int& v : found_values) {
        answer += v;
    }

    std::cout << answer;
    return;
}


int main() {
    // plan, 1 button at a time
    // add onto previous combinations
    

    std::unordered_map<int, Button> buttons;
    encode(buttons);

    partone(buttons);
    std::cout << '\n';
    parttwo(buttons);

    return 0;
}