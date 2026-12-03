#include <iostream>
#include <vector>
#include <algorithm>
#include <ranges>
#include <fstream>
#include <string>

// the succession of waypoints is roygbv
// the robot has a program which tells it to which waypoint to go next

struct Instruction
{
    char waypoint;
    size_t apparitions = 1;
};

int main()
{

    std::ifstream file("input.txt");
    std::string succession = "roygbv";
    char next_waypoint;
    int distance = 0;
    int current_location = 0; // we start on the red waypoint
    // while (file >> next_waypoint) // citesc fiecare waypoint din program
    // {
    //     // roygbv
    //     int count = 0;
    //     size_t index = succession.find(next_waypoint);
    //     if (index == current_location)
    //     {
    //         count = succession.size();
    //     }
    //     else if (index < current_location)
    //     {
    //         count = succession.size() - current_location + index;
    //     }
    //     else
    //     {
    //         count = index - current_location;
    //     }
    //     current_location = index;

    //     distance += count;
    // }
    // std::cout << distance << "\n";

    std::vector<Instruction> instructions;
    while (file >> next_waypoint)
    {
        Instruction temp;
        temp.waypoint = next_waypoint;
        auto it = std::ranges::find(instructions, next_waypoint, &Instruction::waypoint);
        if (it != instructions.end())
            it->apparitions++;
        else
            instructions.push_back(temp);
    }
    std::ranges::sort(instructions, std::ranges::greater{}, &Instruction::waypoint); // sortez crescator
    std::string final_order;
    auto even = [](const Instruction &x)
    { return x.apparitions % 2 == 0; };
    // for (auto &&x : instructions | std::views::filter(even))
    // for (auto &&x : instructions | std::views::take(instructions.size() - 1) | std::views::reverse)

    auto it = std::ranges::find(instructions, 'r', &Instruction::waypoint);

    distance = it->apparitions * succession.size();
    current_location = 0;
    for (auto &&c : succession | std::views::reverse | std::views::take(succession.size() - 1))
    {
        // vbgyor

        auto it = std::ranges::find(instructions, c, &Instruction::waypoint);
        if (it != instructions.end())
        {
            int idx = succession.find(it->waypoint);
            if (idx == current_location)
                distance += succession.size() * it->apparitions;
            else if (idx > current_location)
                distance += (idx - current_location) + succession.size() * (it->apparitions - 1);
            else if (idx < current_location) // nu se va intampla dar ca sa fie
                distance += (succession.size() - current_location + idx) + succession.size()* (it->apparitions - 1);
            current_location = idx;
        }
    }
    std::cout << distance << "\n";

    return 0;
}