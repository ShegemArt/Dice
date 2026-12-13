#include "Dice.h"

// Рассчитывает бросок полученных групп дайсов с модификаторами
int dice(const std::vector<DiceGroup>& groups, std::mt19937& generator)
{
    int total = 0;
    for (const DiceGroup& group : groups)
    {
        std::uniform_int_distribution<int> face(1, group.sides);
        for (int i = 0; i < group.count; ++i)
        {
            total += face(generator);
        }
        total += group.modifier;
    }
    return total;
}
