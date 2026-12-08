#pragma once

#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "game_state.hpp"

enum class TitleOption {
    Start,
    Exit,
    Count
};

struct TitleConfig {
    std::string font_path{"assets/font.ttf"};
    float font_size{36.0f};
    int screen_width{1280};
    int screen_height{720};
};

class TitleScene {
public:
    TitleScene(SDL_Renderer* renderer, const TitleConfig& config);
    ~TitleScene();

    TitleScene(const TitleScene&) = delete;
    TitleScene& operator=(const TitleScene&) = delete;

    bool is_valid() const noexcept { return valid_; }
    void handle_event(const SDL_Event& event, GameState& state);
    void render(SDL_Renderer* renderer) const;

private:
    bool create_label_texture(
        SDL_Renderer* renderer,
        TTF_Font* font,
        const char* text,
        SDL_Color color,
        SDL_Texture*& out_texture,
        SDL_FRect& out_rect
    );
    void destroy_textures() noexcept;

    TitleConfig config_{};
    TitleOption selected_{TitleOption::Start};
    bool valid_{false};

    SDL_Texture* start_texture_{nullptr};
    SDL_Texture* exit_texture_{nullptr};
    SDL_FRect start_text_rect_{};
    SDL_FRect exit_text_rect_{};
};