#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "game_state.hpp"
#include "title.hpp"
#include "setting.hpp"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    IniData ini;
    ini["Audio"]["master_volume"] = "80";
    ini["Audio"]["bgm_enabled"]   = "1";
    ini["Display"]["text_speed"]  = "2";

    save_ini("config.ini", ini, "Game Settings");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    
    if (!TTF_Init()) {
        SDL_Log("TTF_Init failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    constexpr int kWidth{1280};
    constexpr int kHeight{720};

    SDL_Window* window = SDL_CreateWindow("MySDLGame", kWidth, kHeight, 0);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    {
        GameState state{GameState::Title};
        TitleScene title_scene{renderer, TitleConfig{
            .font_path = "assets/font.ttf",
            .font_size = 36.0f,
            .screen_width = kWidth,
            .screen_height = kHeight
        }};

        if (!title_scene.is_valid()) {
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            TTF_Quit();
            SDL_Quit();
            return 1;
        }

        while (state != GameState::Quit) {
            SDL_Event event{};
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    state = GameState::Quit;
                    break;
                }

                if (state == GameState::Title) {
                    title_scene.handle_event(event, state);
                } else if (state == GameState::Playing) {
                    if (event.type == SDL_EVENT_KEY_DOWN &&
                        !event.key.repeat &&
                        event.key.scancode == SDL_SCANCODE_ESCAPE) {
                        state = GameState::Title;
                    }
                }
            }

            if (state == GameState::Title) {
                title_scene.render(renderer);
            } else if (state == GameState::Playing) {
                SDL_SetRenderDrawColor(renderer, 25, 80, 50, 255);
                SDL_RenderClear(renderer);
            }

            SDL_RenderPresent(renderer);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}