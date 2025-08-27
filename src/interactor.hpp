#pragma once

#include <iostream>
#include <vector>
#include <algorithm>

class interactor
{
public:
    interactor(int n);
    ~interactor() = default;
    void swap_box(int idx);
    int throw_ball(int idx) const;
private:
    std::vector<int> boxes;
};