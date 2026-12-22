#include "Game.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>

bool Game::Init(){
    SDL_SetAppMetadata("Niran's Rogue-Like", "0.1", nullptr);
    if(!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    if(!TTF_Init()){
        SDL_Log("TTF_Init failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    return true;
}
void Game::Shutdown(){
    TTF_Quit();
    SDL_Quit();
}