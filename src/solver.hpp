#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <algorithm>

#include "interactor.hpp"

enum class solver_state{
    FIRST_PASS = 0,
    SECOND_PASS_SWAP = 1,
    SECOND_PASS_QUERY = 2,
    SECOND_PASS_FINISHER_SWAP = 3,
    SECOND_PASS_FINISHER_QUERY = 4,
    FINISHED = -1
};

class solver
{
public:
    solver(int n);
    ~solver();
    void update();
    void render(SDL_Renderer* renderer, SDL_Window* window) const;
private:
    interactor* inter;
    void move_index();
    std::vector<int> answer;
    std::vector<int> real;
    std::vector<int> jumps;
    int working_index;

    solver_state state = solver_state::FIRST_PASS;
};