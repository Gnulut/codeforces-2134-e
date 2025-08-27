#include "interactor.hpp"

interactor::interactor(int n)
{
    this->boxes.reserve(n);
    for(int i=0,power;i<n;++i){
        std::cin >> power;
        this->boxes.push_back(power);
    }
}

void interactor::swap_box(int idx)
{
    std::swap(this->boxes[idx], this->boxes[idx+1]);
}

int interactor::throw_ball(int idx) const
{
    int ans = 0;
    while(idx < this->boxes.size()){
        ++ans;
        idx += this->boxes[idx];
    }
    return ans;
}