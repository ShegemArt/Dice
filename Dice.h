#ifndef DICE_H
#define DICE_H

#include <random>
#include <vector>

struct DiceGroup
{
    int count;
    int sides;
    int modifier = 0;
};

int dice(const std::vector<DiceGroup>& groups, std::mt19937& generator);

#endif
