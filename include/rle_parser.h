#pragma once

#include "quadtree.h"
#include <string>


struct RLEHeader {
    int width, height;
    std::string rule;
};

RLEHeader updateHeader(std::string line);
RLEHeader parseHeader(std::string path);
void parseRle(Quadtree& q, std::string path, Point origin);