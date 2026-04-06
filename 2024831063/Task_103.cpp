#include <SDL3/SDL.h>
#include <cmath>

void drawCircle(SDL_Renderer* renderer, int cx, int cy, int radius) {
    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            if (x * x + y * y <= radius * radius) {
                SDL_RenderPoint(renderer, cx + x, cy + y);
            }
        }
    }
}

bool checkCollision(int x1, int y1, int r1, int x2, int y2, int r2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    return dx * dx + dy * dy <= (r1 + r2) * (r1 + r2);
}

int main() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }

    const int width = 800;
    const int height = 600;
    const int radius = 40;
    const int speed = 8;

    SDL_Window* window = SDL_CreateWindow("Task 103", width, height, 0);
    if (!window) return 1;

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) return 1;

    // First circle: moves left to right continuously
    int x1 = radius;
    int y1 = height / 2;

    // Second circle: starts at top-center
    // Assignment says y = 0, but that hides half the circle.
    // Using y = radius makes it fully visible.
    int x2 = width / 2;
    int y2 = radius;

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

if (event.type == SDL_EVENT_KEY_DOWN) {
    switch (event.key.key) {
        case SDLK_UP:    y2 -= 10; break;
        case SDLK_DOWN:  y2 += 10; break;
        case SDLK_LEFT:  x2 -= 10; break;
        case SDLK_RIGHT: x2 += 10; break;
    }
}
        }

        // Keep second circle inside window
        if (x2 < radius) x2 = radius;
        if (x2 > width - radius) x2 = width - radius;
        if (y2 < radius) y2 = radius;
        if (y2 > height - radius) y2 = height - radius;

        // Move first circle continuously
        x1 += 3;
        if (x1 - radius > width) {
            x1 = -radius;
        }

        bool collision = checkCollision(x1, y1, radius, x2, y2, radius);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // First circle
        if (collision) {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        }
        drawCircle(renderer, x1, y1, radius);

        // Second circle
        if (collision) {
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        }
        drawCircle(renderer, x2, y2, radius);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}