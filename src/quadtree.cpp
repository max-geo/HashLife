#include "quadtree.h"

#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <unordered_set>

using namespace::std;


Quadtree::Quadtree(int p_length) {
    length = p_length;
    max_level = log2(length);

    unique_ptr<Node> deadNode = make_unique<Node>(Node{{nullptr, nullptr, nullptr, nullptr}, 0, 0, nullptr});
    dead = deadNode.get();

    unique_ptr<Node> aliveNode = make_unique<Node>(Node{{nullptr, nullptr, nullptr, nullptr}, 1, 0, nullptr});
    alive = aliveNode.get();

    allocatedNodes.push_back(std::move(deadNode));
    allocatedNodes.push_back(std::move(aliveNode));

    Node* child = dead; 

    for (int k = 0; k < max_level; k++){
        array<Node*, 4> children{child, child, child, child};
        child = join(children);
    }

    root = child;
}

Node* Quadtree::join(const array<Node*, 4>& arr) {
    auto it = table.find(arr);
    if (it != table.end()) return it->second;
    
    int new_level = arr[0]->level + 1;

    int new_population = 0; 
    for (const Node* child : arr) new_population += child->population;
    
    unique_ptr<Node> n = make_unique<Node>(Node{arr, new_population, new_level, nullptr});
    Node* result = n.get();
    allocatedNodes.push_back(move(n));
    table.emplace(arr, result);
    return result;
    
}

bool Quadtree::isAlive(Point p, Node* start_n) {
    if (!start_n) start_n = root;

    Node* curr_quad = start_n; 

    int curr_len = pow(2, start_n->level);

    int curr_x = p.x;
    int curr_y = p.y;

    int curr_card;

    // goes down to node representing point p, stores in last `curr_quad`
    for (int i = start_n->level; i > 0; i--){
        bool right_side = curr_x >= curr_len/2;
        bool bottom_side = curr_y >= curr_len/2; 

        curr_card = right_side + 2 * bottom_side;
        curr_quad = curr_quad->children[curr_card];

        if (right_side) curr_x -= curr_len/2;
        if (bottom_side) curr_y -= curr_len/2;
        curr_len /= 2;
    }
    
    if (curr_quad == alive) return true;
    return false;
}


Node* Quadtree::insert(const Point p, Node* start_n) { // NOTE: no check for out of bounds, such a value clamps to maximum, so lower right corner 
    bool from_root = !start_n;
    if (from_root) start_n = root;

    Node* curr_quad = start_n; 

    int curr_len = pow(2, start_n->level);

    int curr_x = p.x;
    int curr_y = p.y;

    int curr_card;
    
    struct PathStep {
        Node* node;
        int cardinality;
    };

    vector<PathStep> path;  

    // goes down to node representing point p, stores in last `curr_quad`
    for (int i = curr_quad->level; i > 0; i--){
        bool right_side = curr_x >= curr_len/2;
        bool bottom_side = curr_y >= curr_len/2; 

        curr_card = right_side + 2 * bottom_side;

        path.push_back({curr_quad, curr_card});

        curr_quad = curr_quad->children[curr_card];

        if (right_side) curr_x -= curr_len/2;
        if (bottom_side) curr_y -= curr_len/2;
        curr_len /= 2;
    }
    
    curr_quad = alive;

    // goes back up, rebuilding nodes and emplacing them into the table
    for (int k = (int)path.size() - 1; k >= 0; k--){
        array<Node*, 4> arr;
        for (int i = 0; i < 4; i++){
            arr[i] = (i == path[k].cardinality) ? curr_quad : path[k].node->children[i];
        }
        curr_quad = join(arr);
    }

    if (from_root) root = curr_quad;

    return curr_quad;
}

/// Calculates center of 4x4 level 2 node
Node* Quadtree::baseCase(Node* n) {
    if (n->result) return n->result;

    Node* center = join({dead, dead, dead, dead});

    for (int i = 1; i <= 2; i++) {
        for (int j = 1; j <= 2; j++) {
            int neighbours = 0;
            bool status = isAlive({i, j}, n);
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if ((dx || dy) && (isAlive({i + dx, j + dy}, n))) neighbours++;
                }
            }
            if (status) {
                if (neighbours == 2 || neighbours == 3) center = insert({i-1, j-1}, center);
            } 
            else if (neighbours == 3) center = insert({i-1, j-1}, center);
        }
    }
    n->result = center;

    return center;
}

Node* Quadtree::assembleAuxNodes(Node* n, char cardinality) {
    auto c = n->children;

    switch (cardinality) {
        case 'N':
            return join({
                c[0]->children[1],
                c[1]->children[0],
                c[0]->children[3],
                c[1]->children[2]
            });

        case 'E':
            return join({
                c[1]->children[2],
                c[1]->children[3],
                c[3]->children[0],
                c[3]->children[1]
            });

        case 'S':
            return join({
                c[2]->children[1],
                c[3]->children[0],
                c[2]->children[3],
                c[3]->children[2]
            });

        case 'W':
            return join({
                c[0]->children[2],
                c[0]->children[3],
                c[2]->children[0],
                c[2]->children[1]
            });

        case 'C':
            return join({
                c[0]->children[3],
                c[1]->children[2],
                c[2]->children[1],
                c[3]->children[0]
            });
    }

    return n;
}

Node* Quadtree::assembleMiddleNode(
    Node* n1, Node* n2, Node* n3,
    Node* n4, Node* n5, Node* n6,
    Node* n7, Node* n8, Node* n9
) {
    Node* nw = join({
        n1->children[3],
        n2->children[2],
        n4->children[1],
        n5->children[0]
    });

    Node* ne = join({
        n2->children[3],
        n3->children[2],
        n5->children[1],
        n6->children[0]
    });

    Node* sw = join({
        n4->children[3],
        n5->children[2],
        n7->children[1],
        n8->children[0]
    });

    Node* se = join({
        n5->children[3],
        n6->children[2],
        n8->children[1],
        n9->children[0]
    });

    return join({nw, ne, sw, se});
}

Node* Quadtree::getCenterNode(Node* n) {
    return join({
        n->children[0]->children[3], 
        n->children[1]->children[2], 
        n->children[2]->children[1],
        n->children[3]->children[0] 
    });
}

Node* Quadtree::evolve(Node* n, Speed speed) {
    if (n->level == 2) return baseCase(n);
    if (n->result) return n->result;
    else {
        Node* node1Res = evolve(n->children[0], speed);
        Node* node2Res = evolve(assembleAuxNodes(n, 'N'), speed);
        Node* node3Res = evolve(n->children[1], speed);
        Node* node4Res = evolve(assembleAuxNodes(n, 'W'), speed);
        Node* node5Res = evolve(assembleAuxNodes(n, 'C'), speed);
        Node* node6Res = evolve(assembleAuxNodes(n, 'E'), speed);
        Node* node7Res = evolve(n->children[2], speed);
        Node* node8Res = evolve(assembleAuxNodes(n, 'S'), speed);
        Node* node9Res = evolve(n->children[3], speed);

        Node* intermediateNode1 = join({node1Res, node2Res, node4Res, node5Res});
        Node* intermediateNode2 = join({node2Res, node3Res, node5Res, node6Res});
        Node* intermediateNode3 = join({node4Res, node5Res, node7Res, node8Res});
        Node* intermediateNode4 = join({node5Res, node6Res, node8Res, node9Res});

        Node* result;

        if (speed == Speed::FAST) {   
            result = join({
            evolve(intermediateNode1, speed),
            evolve(intermediateNode2, speed),
            evolve(intermediateNode3, speed),
            evolve(intermediateNode4, speed)
            });
        } else {
            result = join({
            getCenterNode(intermediateNode1),
            getCenterNode(intermediateNode2),
            getCenterNode(intermediateNode3),
            getCenterNode(intermediateNode4)
        }
    );
}
        
        n->result = result;

        return result;
    }
}

Node* Quadtree::expandRoot() {
    Node* old = root;

    Node* d = dead;
    for (int i = 0; i < old->level - 1; i++) {
        d = join({d, d, d, d});
    }

    Node* nw = join({d, d, d, old->children[0]});
    Node* ne = join({d, d, old->children[1], d});
    Node* sw = join({d, old->children[2], d, d});
    Node* se = join({old->children[3], d, d, d});

    root = join({nw, ne, sw, se});

    length *= 2;
    max_level++;

    return root;
}

void Quadtree::recurse(vector<Cell>& cells, Node* n, Point curr_position, int curr_length) {
    if (n->children[0] != nullptr) {
        // NOTE: idea for pruning if I remove paddings   
        // if (n->population == pow(2, 2*n->level)) {
        //     cells.push_back({curr_position.x, curr_position.y, curr_length});

        // } else 
        for (int i = 0; i < 4; i++) {
            Node* c = n->children[i];
            if (c->population > 0){
                Point new_position = {curr_position.x + (i & 1) * curr_length/2, curr_position.y + (i>>1) * curr_length/2}; // bit trick
                recurse(cells, c, new_position, curr_length/2);
            }
        }

    } else {
        cells.push_back({curr_position.x, curr_position.y, curr_length});
    }
}

vector<Cell> Quadtree::aliveCells(Node* start_n) {
    if (!start_n) start_n = root;

    vector<Cell> cells; 
    recurse(cells, start_n, {0, 0}, pow(2, start_n->level));

    return cells;
}