#include "quadtree.h"
#include "rle_parser.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <string>



void paintRects(SDL_Renderer *ren, const std::vector<Cell>& cells, int CELL_SIZE, float PADDING, float ox, float oy)
{
    SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
    for (const auto& cell : cells)
    {
        SDL_FRect rect{ox + cell.x * CELL_SIZE + PADDING, oy + cell.y * CELL_SIZE + PADDING, cell.length * CELL_SIZE - PADDING,
                       cell.length * CELL_SIZE - PADDING};
        SDL_RenderFillRect(ren, &rect);
    }
}


int main(int argc, char *argv[])
{   
    // TODO: zoom in, adjust cellsize without grid depending on it etc.
    /// Handle command-line arguments
    std::string PATTERN_PATH;
    Speed speed = Speed::NORMAL;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        if (arg == "--fast") speed = Speed::FAST;
        else if (arg == "--hyper") speed = Speed::HYPER;
        else PATTERN_PATH = arg;
    }

    if (PATTERN_PATH.empty()) {
        std::cout << "PATH NOT SET!" << std::endl;
        return 1;
    }
    
    /// Read RLE header
    RLEHeader header;
    try {
        header = parseHeader(PATTERN_PATH);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << " (" << PATTERN_PATH << ")\n";
        return 1;
    }

    SDL_Init(SDL_INIT_VIDEO);
    std::cout << "PROGRAM STARTED\n";

    /// check screen (not window's) size
    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(display);

    int w, h;
    w = mode->w;
    h = mode->h;

    /// pattern's biggest dimension
    int Q_LENGTH = (header.height < header.width) ? header.width : header.height;

    /// put pattern in a box, get it's length
    int pow_of_2 = 2;
    while (pow_of_2 < Q_LENGTH) {pow_of_2 *= 2;}
    
    Q_LENGTH = pow_of_2;

    /// set cell's size to fill screen
    int CELL_SIZE = std::min(w, h)/Q_LENGTH; 
    const float PADDING = CELL_SIZE / 5;
    CELL_SIZE = std::min(w, h)/(Q_LENGTH + PADDING);
    
    float ox = (w - Q_LENGTH * CELL_SIZE) / 2.0f;
    float oy = (h - Q_LENGTH * CELL_SIZE) / 2.0f;

    Quadtree q = Quadtree(Q_LENGTH);

    SDL_Window *win = SDL_CreateWindow("Life", Q_LENGTH * CELL_SIZE + 2 * PADDING, Q_LENGTH * CELL_SIZE + 2 * PADDING,
                                       SDL_WINDOW_FULLSCREEN);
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

    Point origin = {(Q_LENGTH - header.width) / 2, (Q_LENGTH - header.height) / 2};
    parseRle(q, PATTERN_PATH, origin);

    SDL_Event e;

    bool quit = false;

    while (!quit)
    { // main loop
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_EVENT_QUIT:
                quit = true; break;
            case SDL_EVENT_KEY_DOWN:
                switch (e.key.key)
                {
                case SDLK_SPACE:
                    q.expandRoot();
                    q.root = q.evolve(q.root, speed);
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
        paintRects(ren, cells, CELL_SIZE, PADDING, ox, oy);
        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
