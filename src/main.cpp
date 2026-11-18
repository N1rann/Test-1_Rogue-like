#include<iostream>
#include<SDL3/SDL.h>
//#include<nlohmann/json.hpp>

int main(int argc, char* argv[]){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        std::cerr << "what" << SDL_GetError() << "\n";
        return 1;
    }

    struct Conf_Window
    {
        /* data */
        const char* title;
        int w;
        int h;
    };

    Conf_Window config = {
        .title = "テスト",
        .w = 800,
        .h = 600,
    };
    
    SDL_Window* window = SDL_CreateWindow(
        config.title,
        config.w,
        config.h,
        SDL_WINDOW_RESIZABLE
    );
    SDL_SetWindowPosition(
        window,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED
    );

    bool running = true;
    while(running){
        SDL_Event ev;
        while(SDL_PollEvent(&ev)){
            if(ev.type==SDL_EVENT_QUIT){
                running = false;
            }
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}