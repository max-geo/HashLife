#include "quadtree.h"
#include <SDL3/SDL.h>
#include <iostream>

void paintRects(SDL_Renderer *ren, std::vector<Cell> &cells, int cell_size, int padding)
{
    SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
    for (auto cell : cells)
    {
        SDL_FRect rect{cell.x * cell_size + padding, cell.y * cell_size + padding, cell.length * cell_size - padding,
                       cell.length * cell_size - padding};
        SDL_RenderFillRect(ren, &rect);
    }
}


int main(int argc, char *argv[])
{
    // TODO: zoom in, adjust cellsize without grid depending on it etc.

    constexpr int q_length = 4;
    constexpr int cell_size = 25;
    constexpr int padding = cell_size / 5;

    Quadtree q = Quadtree(q_length);

    SDL_Init(SDL_INIT_VIDEO);
    std::cout << "PROGRAM STARTED\n";

    SDL_Window *win = SDL_CreateWindow("Life", q_length * cell_size + 2 * padding, q_length * cell_size + 2 * padding,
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
        paintRects(ren, cells, cell_size, padding);
        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
