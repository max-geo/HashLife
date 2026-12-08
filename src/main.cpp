#include "quadtree.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <string>

void paintRects(SDL_Renderer *ren, std::vector<Cell> &cells, int CELL_SIZE, float PADDING)
{
    SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
    for (auto cell : cells)
    {
        SDL_FRect rect{cell.x * CELL_SIZE + PADDING, cell.y * CELL_SIZE + PADDING, cell.length * CELL_SIZE - PADDING,
                       cell.length * CELL_SIZE - PADDING};
        SDL_RenderFillRect(ren, &rect);
    }
}


int main(int argc, char *argv[])
{
    // TODO: zoom in, adjust cellsize without grid depending on it etc.
    if (argc < 2) {
        std::cerr << "Arguments missing. [Q_LENGTH]";
    }
    
    int Q_LENGTH = std::stoi(argv[1]);
    constexpr int CELL_SIZE = 25;
    constexpr float PADDING = CELL_SIZE / 5;

    Quadtree q = Quadtree(Q_LENGTH);

    SDL_Init(SDL_INIT_VIDEO);
    std::cout << "PROGRAM STARTED\n";

    SDL_Window *win = SDL_CreateWindow("Life", Q_LENGTH * CELL_SIZE + 2 * PADDING, Q_LENGTH * CELL_SIZE + 2 * PADDING,
                                       SDL_WINDOW_BORDERLESS);
    if (win == nullptr)
    {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, NULL);
    if (ren == nullptr)
    {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }
    
    q.insert({1, 0});
    q.insert({2, 1});
    q.insert({0, 2});
    q.insert({1, 2});
    q.insert({2, 2});

    SDL_Event e;

    bool quit = false;

    while (!quit)
    { // main loop
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_EVENT_QUIT:
                quit = true;
            case SDL_EVENT_KEY_DOWN:
                switch (e.key.key)
                {
                case SDLK_SPACE:
                    q.expandRoot();
                    q.root = q.evolve(q.root);
                    break;
                case SDLK_Q:
                    quit = true;
                    break;
                }
            }
        }
        SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(ren);
        std::vector<Cell> cells = q.aliveCells();
        paintRects(ren, cells, CELL_SIZE, PADDING);
        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
