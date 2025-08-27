#include "solver.hpp"

solver::solver(int n)
{
    this->answer.assign(n, 0);
    this->real.assign(n, 0);
    this->jumps.assign(n+2, 0);
    this->working_index = n-1;
    this->inter = new interactor(n);
}

solver::~solver()
{
    delete this->inter;
}

void solver::update()
{
    switch(this->state){
        case solver_state::FIRST_PASS: {
            if(this->jumps[working_index+1] == this->jumps[working_index+2]){
                this->jumps[working_index] = this->jumps[working_index+1]+1;
            } else {
                this->jumps[working_index] = this->inter->throw_ball(working_index);
                this->real[working_index] = this->answer[working_index] = 1 + (jumps[working_index] != jumps[working_index+1]+1);
            }
            if(!working_index--){
                working_index = 0;
                this->state = solver_state::SECOND_PASS_SWAP;
            }
            break;
        }
        case solver_state::SECOND_PASS_SWAP: {
            if(this->answer[this->working_index]!=0){
                if(++this->working_index == this->answer.size()-1){
                    this->state = solver_state::SECOND_PASS_FINISHER_SWAP;
                }
            }else{
                std::swap(this->real[working_index], this->real[working_index+1]);
                this->inter->swap_box(working_index);
                this->working_index++;
                this->state = solver_state::SECOND_PASS_QUERY;
            }
            break;
        }
        case solver_state::SECOND_PASS_QUERY: {
            int jumps_now = this->inter->throw_ball(this->working_index);
            this->real[this->working_index] = this->answer[this->working_index-1] = 1 + (jumps_now != jumps[this->working_index+1] + 1);
            if(++this->working_index == this->answer.size()-1){
                this->state = solver_state::SECOND_PASS_FINISHER_SWAP;
            }else{
                this->state = solver_state::SECOND_PASS_SWAP;
            }
            break;
        }
        case solver_state::SECOND_PASS_FINISHER_SWAP: {
            std::swap(this->real[this->working_index-1], this->real[this->working_index]);
            this->inter->swap_box(this->working_index-1);
            this->state = solver_state::SECOND_PASS_FINISHER_QUERY;
            break;
        }
        case solver_state::SECOND_PASS_FINISHER_QUERY: {
            int jumps_now = this->inter->throw_ball(this->working_index-1);
            this->real[working_index-1] = this->answer[working_index] = 1 + (jumps_now == 1);
            // this->working_index++;
            this->state == solver_state::FINISHED;
            break;
        }
        case solver_state::FINISHED: {
            break;
        }
    }
}

void solver::move_index()
{

}

void solver::render(SDL_Renderer* renderer, SDL_Window* window) const
{
    SDL_Texture *answer_image, *real_image, *jumps_image;
    int window_width, window_height;
    SDL_GetWindowSize(window, &window_width, &window_height);
    constexpr float array_width_ratio = 0.7f; 
    const int array_image_width = array_width_ratio*window_width;
    const int each_array_width = array_image_width/this->answer.size();
    const int each_array_height = (int)(window_height * 0.2f);
    answer_image = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, array_image_width, each_array_height);
    real_image = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, array_image_width, each_array_height);
    jumps_image = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, array_image_width, each_array_height);
    // SDL_Log("image pointer: %p %p", answer_image, jumps_image);
    {
        constexpr float scale = 3.0;
        SDL_FRect rect{.x = 0.f, .y = 0.f, .w = (float)each_array_width, .h = (float)each_array_height};
        SDL_SetRenderTarget(renderer, answer_image);
        SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
        SDL_RenderClear(renderer);
        for(int i=0; i<this->answer.size(); ++i) {
            if(i==this->working_index - (this->state == solver_state::SECOND_PASS_QUERY)){
                SDL_SetRenderDrawColorFloat(renderer, 0.2f, 1.0f, 0.2f, 1.0f);
            }else{
                SDL_SetRenderDrawColorFloat(renderer, 0.8f, 0.5f, 0.2f, 1.0f);
            }
            SDL_RenderRect(renderer, &rect);
            SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.3f, 0.3f, 1.0f);
            SDL_SetRenderScale(renderer, scale, scale);
            if(this->answer[i]==0){
                SDL_RenderDebugText(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "?");
            }else{
                SDL_RenderDebugTextFormat(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "%d", this->answer[i]);
            }
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            rect.x += rect.w;
        }

        rect.x = 0.f;
        rect.y = 0.f;
        SDL_SetRenderTarget(renderer, real_image);
        SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
        SDL_RenderClear(renderer);
        for(int i=0; i<this->answer.size(); ++i) {
            if(i==this->working_index - (this->state == solver_state::SECOND_PASS_FINISHER_QUERY)){
                SDL_SetRenderDrawColorFloat(renderer, 0.2f, 1.0f, 0.2f, 1.0f);
            }else{
                SDL_SetRenderDrawColorFloat(renderer, 0.8f, 0.5f, 0.2f, 1.0f);
            }
            SDL_RenderRect(renderer, &rect);
            SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.3f, 0.3f, 1.0f);
            SDL_SetRenderScale(renderer, scale, scale);
            if(this->real[i]==0){
                SDL_RenderDebugText(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "?");
            }else{
                SDL_RenderDebugTextFormat(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "%d", this->real[i]);
            }
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            rect.x += rect.w;
        }

        rect.x = 0.f;
        rect.y = 0.f;
        SDL_SetRenderTarget(renderer, jumps_image);
        SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
        SDL_RenderClear(renderer);
        switch(this->state){
            case solver_state::SECOND_PASS_QUERY:
            case solver_state::SECOND_PASS_SWAP:
            case solver_state::SECOND_PASS_FINISHER_SWAP:
            case solver_state::SECOND_PASS_FINISHER_QUERY: {
                for(int i=0; i<this->answer.size(); ++i) {
                    if(i < this->working_index + (this->state == solver_state::SECOND_PASS_FINISHER_SWAP || this->state == solver_state::SECOND_PASS_FINISHER_QUERY)){
                        SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
                        SDL_RenderRect(renderer, &rect);
                    }else{
                        if(i==this->working_index){
                            SDL_SetRenderDrawColorFloat(renderer, 0.2f, 1.0f, 0.2f, 1.0f);
                        }else{
                            SDL_SetRenderDrawColorFloat(renderer, 0.8f, 0.5f, 0.2f, 1.0f);
                        }
                        SDL_RenderRect(renderer, &rect);
                        SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.3f, 0.3f, 1.0f);
                        SDL_SetRenderScale(renderer, scale, scale);
                        SDL_RenderDebugTextFormat(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "%d", this->jumps[i]);
                        SDL_SetRenderScale(renderer, 1.0f, 1.0f);
                    }
                    rect.x += rect.w;
                }
                break;
            }
            default: {
                for(int i=0; i<this->answer.size(); ++i) {
                    if(i==this->working_index){
                        SDL_SetRenderDrawColorFloat(renderer, 0.2f, 1.0f, 0.2f, 1.0f);
                    }else{
                        SDL_SetRenderDrawColorFloat(renderer, 0.8f, 0.5f, 0.2f, 1.0f);
                    }
                    SDL_RenderRect(renderer, &rect);
                    SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.3f, 0.3f, 1.0f);
                    SDL_SetRenderScale(renderer, scale, scale);
                    SDL_RenderDebugTextFormat(renderer, (rect.x + rect.w/2.0f)/scale, (rect.h/2.0f)/scale, "%d", this->jumps[i]);
                    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
                    rect.x += rect.w;
                }
                break;
            }
        }

        rect.x = 0.f;
        rect.y = (float)(window_height-rect.h);
        rect.w = (float)window_width;
        SDL_SetRenderTarget(renderer, nullptr);
        SDL_RenderTexture(renderer, answer_image, nullptr, &rect);
        rect.y -= rect.h*2.0f;
        SDL_RenderTexture(renderer, real_image, nullptr, &rect);
        rect.y -= rect.h*2.0f;
        SDL_RenderTexture(renderer, jumps_image, nullptr, &rect);
    }

    SDL_DestroyTexture(answer_image);
    SDL_DestroyTexture(real_image);
    SDL_DestroyTexture(jumps_image);
}