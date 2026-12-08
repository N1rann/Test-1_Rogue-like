#include "title.hpp"

TitleScene::TitleScene(SDL_Renderer* renderer, const TitleConfig& config)
    : config_{config} {
    TTF_Font* font = TTF_OpenFont(config_.font_path.c_str(), config_.font_size);
    if (!font) {
        SDL_Log("TTF_OpenFont failed (%s): %s", config_.font_path.c_str(), SDL_GetError());
        return;
    }

    const SDL_Color white{255, 255, 255, 255};
    if (!create_label_texture(renderer, font, "開始", white, start_texture_, start_text_rect_) ||
        !create_label_texture(renderer, font, "終了", white, exit_texture_, exit_text_rect_)) {
        TTF_CloseFont(font);
        destroy_textures();
        return;
    }

    TTF_CloseFont(font);

    const float box_w{320.0f};
    const float box_h{64.0f};
    const float center_x{(static_cast<float>(config_.screen_width) - box_w) * 0.5f};

    start_text_rect_.x = center_x + (box_w - start_text_rect_.w) * 0.5f;
    start_text_rect_.y = 280.0f + (box_h - start_text_rect_.h) * 0.5f;

    exit_text_rect_.x = center_x + (box_w - exit_text_rect_.w) * 0.5f;
    exit_text_rect_.y = 380.0f + (box_h - exit_text_rect_.h) * 0.5f;

    valid_ = true;
}

TitleScene::~TitleScene() {
    destroy_textures();
}

bool TitleScene::create_label_texture(
    SDL_Renderer* renderer,
    TTF_Font* font,
    const char* text,
    SDL_Color color,
    SDL_Texture*& out_texture,
    SDL_FRect& out_rect
) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, 0, color);
    if (!surface) {
        SDL_Log("TTF_RenderText_Blended failed (%s): %s", text, SDL_GetError());
        return false;
    }

    out_texture = SDL_CreateTextureFromSurface(renderer, surface);
    out_rect.w = static_cast<float>(surface->w);
    out_rect.h = static_cast<float>(surface->h);
    SDL_DestroySurface(surface);

    if (!out_texture) {
        SDL_Log("SDL_CreateTextureFromSurface failed (%s): %s", text, SDL_GetError());
        return false;
    }

    return true;
}

void TitleScene::destroy_textures() noexcept {
    if (start_texture_) {
        SDL_DestroyTexture(start_texture_);
        start_texture_ = nullptr;
    }
    if (exit_texture_) {
        SDL_DestroyTexture(exit_texture_);
        exit_texture_ = nullptr;
    }
}

void TitleScene::handle_event(const SDL_Event& event, GameState& state) {
    if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat) {
        return;
    }

    switch (event.key.scancode) {
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_W: {
            int idx = static_cast<int>(selected_);
            int count = static_cast<int>(TitleOption::Count);
            selected_ = static_cast<TitleOption>((idx - 1 + count) % count);
            break;
        }
        case SDL_SCANCODE_DOWN:
        case SDL_SCANCODE_S: {
            int idx = static_cast<int>(selected_);
            int count = static_cast<int>(TitleOption::Count);
            selected_ = static_cast<TitleOption>((idx + 1) % count);
            break;
        }
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_SPACE: {
            if (selected_ == TitleOption::Start) {
                state = GameState::Playing;
            } else if (selected_ == TitleOption::Exit) {
                state = GameState::Quit;
            }
            break;
        }
        default:
            break;
    }
}

void TitleScene::render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, 20, 24, 40, 255);
    SDL_RenderClear(renderer);

    const float box_w{320.0f};
    const float box_h{64.0f};
    const float center_x{(static_cast<float>(config_.screen_width) - box_w) * 0.5f};

    SDL_FRect start_rect{center_x, 280.0f, box_w, box_h};
    SDL_FRect exit_rect{center_x, 380.0f, box_w, box_h};

    if (selected_ == TitleOption::Start) {
        SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 120, 120, 140, 255);
    }
    SDL_RenderRect(renderer, &start_rect);

    if (selected_ == TitleOption::Exit) {
        SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 120, 120, 140, 255);
    }
    SDL_RenderRect(renderer, &exit_rect);

    if (start_texture_) {
        SDL_RenderTexture(renderer, start_texture_, nullptr, &start_text_rect_);
    }
    if (exit_texture_) {
        SDL_RenderTexture(renderer, exit_texture_, nullptr, &exit_text_rect_);
    }
}