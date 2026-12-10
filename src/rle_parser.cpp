#include "rle_parser.h"
#include "quadtree.h"
#include <regex>
#include <cctype>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <stdexcept>

using namespace std;


RLEHeader updateHeader(string line) {
    const regex pattern(
        R"(^\s*x\s*=\s*(\d+)\s*,\s*y\s*=\s*(\d+)\s*(?:,\s*rule\s*=\s*([^\s,]+))?\s*$)"
    );

    smatch matches;

    if (!regex_match(line, matches, pattern)) {
        throw runtime_error("Invalid RLE header");
    }

    RLEHeader header;
    header.width = stoi(matches[1].str());
    header.height = stoi(matches[2].str());

    if (matches[3].matched) {
        header.rule = matches[3].str();
    }

    return header;
}

RLEHeader parseHeader(string path) {
    ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Couldn't open file, probably a wrong path.");
    }

    string line;

    RLEHeader header;

    while (getline(file, line)) {
        if (line.empty()) continue;
        
        if (line[0] == 'x') {
            header = updateHeader(line);
            continue;
        }
    }
    return header;
}

int calculateCount(vector<int> digits) {
    int count = 0;
    for (int d : digits) {
        count = count * 10 + d;
    }
    return count;
}

void resetCount(vector<int>& digits, int& count) {
    digits.clear(); 
    count = 1;
}

void parseRle(Quadtree& q, string path, Point origin) {
    ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Couldn't open file, probably a wrong path.");
    } 

    string line;

    int i = 0;
    int j = 0;
    int count = 1;
    vector<int> digits;
    
    while (getline(file, line)) {
        if (line.empty() || line[0] == 'x' || line[0] == '#') continue;
        
        for (char ch : line) {
            if (isdigit(static_cast<unsigned char>(ch))) {  
                digits.push_back(ch - '0');
                count = calculateCount(digits);
            } else switch(ch) {
                case 'b': 
                    i += count;
                    resetCount(digits, count);
                    break;
                    
                case 'o': 
                    for (int c = 0; c < count; c++) {
                        q.insert({origin.x + i, origin.y + j});
                        i++;
                    }
                    resetCount(digits, count);
                    break;

                case '$' :
                    j += count;
                    i = 0;
                    resetCount(digits, count);
                    break;

                case '!':
                    return;
            } 
        }
    }
}