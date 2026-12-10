#pragma once

#include <vector>
#include <memory>
#include <array>
#include <unordered_map>


enum class Speed {NORMAL, FAST, HYPER};

struct Point {
    int x;
    int y;
};

struct Cell {
    int x, y, length;
};

struct Node {
    std::array<Node*, 4> children;

    int population;
    int level;

    Node* result = nullptr; //middle half-size square after 2^(k-2) generations
};

struct NodeArrayHash {
    std::size_t operator()(const std::array<Node*, 4>& a) const noexcept {
        std::size_t h = 0;
        for (Node* p : a) {
            h ^= std::hash<Node*>{}(p) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        }
        return h;
    }
}; 

class Quadtree {
public:
    Quadtree(int p_length);

    Node* root = nullptr;
    
    Node* insert(Point p, Node* start_n = nullptr);
    Node* evolve(Node* n, Speed speed);
    Node* expandRoot();
    
    std::vector<Cell> aliveCells(Node* start_n = nullptr);

private:
    int length;
    int max_level;

    Node* dead;
    Node* alive;
    
    Node* join(const std::array<Node*, 4>& arr);

    Node* baseCase(Node* n);
    Node* assembleAuxNodes(Node* n, char cardinality);
    Node* assembleMiddleNode(
        Node* n1, Node* n2, Node* n3,
        Node* n4, Node* n5, Node* n6,
        Node* n7, Node* n8, Node* n9
    );
    Node* getCenterNode(Node* n);

    bool isAlive(Point p, Node* start_n = nullptr);

    void recurse(std::vector<Cell>& cells, Node* n, Point curr_position, int curr_length);

    std::unordered_map<std::array<Node*, 4>, Node*, NodeArrayHash> table;

    std::vector<std::unique_ptr<Node>> allocatedNodes;
};