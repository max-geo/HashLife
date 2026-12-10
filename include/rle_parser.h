#pragma once

#include "quadtree.h"
#include <string>


struct RLEHeader {
    int width, height;
    std::string rule;
};

RLEHeader parseHeader(std::string line);
RLEHeader updateHeader(std::string line);
void parseRle(Quadtree& q, std::string path);