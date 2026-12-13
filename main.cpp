#include "Dice.h"

#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <map>
#include <limits>
#include <stdexcept>

namespace
{

    bool parseDice(std::string input, std::vector<DiceGroup>& groups)
    {
        std::regex pattern(R"((\d+)d(\d+)([+-]\d+)?(?:\+(.+))?)");
        std::smatch match;

        if (input.empty())
            return false;

        try
        {
            while (!input.empty())
            {
                if (!std::regex_match(input, match, pattern))
                    return false;

                DiceGroup group{};

                group.count = std::stoi(match[1].str());
                group.sides = std::stoi(match[2].str());
                group.modifier = match[3].matched ? std::stoi(match[3].str()) : 0;

                if (group.count <= 0 || group.sides <= 0)
                    return false;

                groups.push_back(group);

                input = match[4].str();
            }
        }
        catch (const std::out_of_range&)
        {
            return false;
        }

        return true;
    }

    bool inputDice(std::vector<DiceGroup>& groups)
    {
        std::cout << "Enter dice group: ";

        std::string input;

        if (!std::getline(std::cin, input))
            return false;

        if (!parseDice(input, groups))
        {
            std::cout << "Invalid input\n";
            return false;
        }

        return true;
    }

    void rollDice(std::mt19937& generator)
    {
        std::vector<DiceGroup> groups;

        if (!inputDice(groups))
            return;

        std::cout << "Result: " << dice(groups, generator) << '\n';
    }

    void makeStatistic(std::mt19937& generator)
    {
        std::vector<DiceGroup> groups;

        if (!inputDice(groups))
            return;

        constexpr int trials = 200000;

        std::map<int, int> statistics;

        for (int i = 0; i < trials; ++i)
        {
            int result = dice(groups, generator);
            statistics[result]++;
        }

        std::ofstream file("stats.txt");

        if (!file)
        {
            std::cout << "Cannot open file\n";
            return;
        }

        for (const auto& entry : statistics)
        {
            file << entry.first << ' ' << entry.second << '\n';
        }

        file.close();

        if (file)
            std::cout << "statistic is made\n";
        else
            std::cout << "Error writing file\n";
    }

}

int main()
{
    std::mt19937 generator(std::random_device{}());

    std::string choice;

    while (true)
    {
        std::cout << "\nr - to roll your dies; "
            "st - to make statistic of dice group\n";

        if (!std::getline(std::cin, choice))
            break;

        if (choice == "r")
            rollDice(generator);
        else if (choice == "st")
            makeStatistic(generator);
        else
            break;
    }

    return 0;
}