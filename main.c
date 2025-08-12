#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define WIDTH 600
#define HEIGHT 400

int main()
{

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() == false)
    {
        SDL_Log("SDL could not initialize ttf! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("mak kau hijau", WIDTH, HEIGHT, 0);

    if (!window)
    {
        SDL_Log("SDL could not initialize window! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(window, "gpu");

    if (!renderer)
    {
        SDL_Log("SDL could not initialize renderer! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("/home/teguhbayu/Downloads/roboto/static/Roboto-Regular.ttf", 24);
    SDL_Surface *text = TTF_RenderText_Solid(font, "Hi from SDL", 24, (SDL_Color){18, 18, 18});
    // SDL_DestroySurface(text);
    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, text);
    SDL_FRect Message_rect;

    Message_rect.h = 30;
    Message_rect.w = 180;
    Message_rect.x = WIDTH / 2 - Message_rect.w / 2;
    Message_rect.y = HEIGHT / 2 - Message_rect.h / 2;

    SDL_SetRenderDrawColor(renderer, 241, 241, 241, 255);

    bool quit = false;

    while (quit != true)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event) != 0)
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
                quit = true;
                break;
            default:
                break;
            }
        }
        SDL_RenderClear(renderer);

        SDL_RenderTexture(renderer, textTexture, NULL, &Message_rect);
        SDL_RenderPresent(renderer);

        SDL_Delay(17);
    }

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    TTF_Quit();
    SDL_Quit();
    return 0;
}