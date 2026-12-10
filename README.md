# HashLife
A Conway's Game of Life simulator implemented in C++20 using a quadtree-based Hashlife algorithm.
<p align="center">
  <img src="./showcase.gif" alt="HashLife simulation showcase" width="700">
</p>

## About
An implementation of a popular [Game of Life](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life) algorithm, build for simulating a great number of generations into the future.
The algorithm makes use of hash-consing and memoization in order to take advantage of spacial structure and repeated patterns.

## How it works

### Quadtree representation
The world is represented by a quadtree. The rule is that every node stores 4 child nodes, so the quadtree is built recursively from the root and is of course balanced. Each cell is thus represented by a leaf. 
I use hash consing, so that we do not store multiple copies of identical nodes. There is only one node of each kind, stored in a hashtable mapping 4 children to a parent. Every parent node that owns that type of node points to one address.

### Hashlife algorithm
Hashlife is a memoized algorithm. It's good for repetitive/predictable patterns. Here's how it works.

Rather than updating the entire board one generation at a time, we store, for each node a result node, representing the center after 2^(k-2) generations. Links at the bottom for math explanations.

1. Divides a region into 9 overlapping subregions.
2. Recursively calculates the evolution of those subregions.
3. Combines their results to obtain the evolution of the central region.
4. Stores the result so that the same configuration does not need to be calculated again.

The amount of time skipped depends on the size of the quadtree. The bigger the better.
For instance, for a level 10 quadtree, so a grid of 1024x1024 we skip 256 generations for call. Quite nifty!
And this can be accelerated even more:

### Going hyper!

Hyperspeed can be achieved by adding padding around the root on each iteration. The more padding, the bigger the quadtree, the more generations skipped per evolve call. Of course, within limits.

## Features
* Increment a pattern by one generation (--normal)
* Increment a pattern by 2^(k-2) generations (--fast)
* Import and load a GoL pattern by RLE format
* Memoization of previously calculated evolutions
* Expandable simulation boundaries
  
## Build and running
Clone the repo: 
```
git clone https://github.com/max-geo/HashLife
cd HashLife
```

Build: 
``` 
cmake -S . -B build
cmake --build build
```

Run:
```
.\build\Debug\life.exe "INSERT PATH TO PATTERN .RLE FILE HERE" 
```

Speed can be chosen with an extra flag --normal or --fast, added at the end of the run command.
Normal advances one generation. Fast, by 2^(k-2). 
Use `space` to advance the sim. `q` to quit.

## I got too lazy to do these last items
I want to work on something else now, so here's the planned but not yet implemented remaining features and fixes:

** Features: **
* Zoom in/out
* Restart sim button
* Implementation for --hyper speed
* Jump target amount of generations (by using a hybrid speed)
* UI :)

** Fixes: ** 
* Parsing a pattern of about 400k lines was not a nice thing to do according to the program
* --fast patterns are rendered poorly (resizing of root introduces rendering issues); the algorithm is fine I believe
* Out of bounds cells get clamped
* Some error catching and reporting
* RLE parsing rigorousness

## References
[wiki](https://en.wikipedia.org/wiki/Hashlife)
[RLEpatterns](https://conwaylife.appspot.com/library/)
[blog](https://www.dev-mind.blog/hashlife/)
