#pragma once

#include <vector>

struct Action {
    int idPhil;
    int fork;
    int operation;
};

void verify_logic(const std::vector<Action>& actions);
