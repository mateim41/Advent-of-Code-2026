#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <ranges>
#include <span>

// In a list you have ids for different things
// Find the 3 most common ids which represent
// contraptions, apparatuses, and gizmos
// Multiply the ids and return the result

struct Id
{
    std::string id = "";
    int count = 1;
    Id(std::string id = "-1", int count = 1) : id(id), count(count) {}
};

void dictionary_method()
{
    std::unordered_map<std::string, int> map;
    std::ifstream file("input.txt");
    std::string id = "";

    while (file >> id)
    {
        map[id]++;
    }

    std::vector<std::pair<std::string, int>> crate_ids;
    for (auto &&i : map)
    {
        crate_ids.push_back(i);
    }
    /*
        std::ranges::sort(crate_ids,
        [](const std::pair<std::string, int>& a,
           const std::pair<std::string, int>& b) {
                return std::get<int>(a) > std::get<int>(b);
                return a.second > b.second;
           }
        )
    */
    std::ranges::sort(crate_ids, std::greater{}, &std::pair<std::string, int>::second);
    // for (const auto& [id, count] : crate_ids)
    // {
    //      structured binding
    // }
    int most_common_ids = 1;
    for (auto &&x : crate_ids | std::views::take(3))
    {
        most_common_ids *= stoi(x.first);
    }

    int least_common_ids = 1;
    int offset = crate_ids.size() > 3 ? crate_ids.size() - 3 : 0;
    for (auto &&x : crate_ids | std::views::drop(crate_ids.size() - 3) | std::views::take(3))
    {
        least_common_ids *= stoi(x.first);
    }
    std::pair<int, int> common_ids(most_common_ids, least_common_ids);
    std::cout << common_ids.first << " " << common_ids.second << "\n";
}

int main()
{
    std::vector<Id> list; // id list
    std::ifstream fin("input.txt");
    std::string str_id;

    while (fin >> str_id)
    {
        bool exists = false;
        for (size_t i = 0; i < list.size(); i++)
        {
            if (list[i].id == str_id)
            {
                list[i].count++;
                exists = true;
                break;
            }
        }
        if (!exists)
        {
            list.push_back(Id(str_id));
        }
    }
    // std::ranges::sort(list, [](const Id &left, const Id &right)
    //                   { return left.count > right.count; });
    std::ranges::sort(list, std::greater{}, &Id::count); // same as above, third argument <- projection

    // list | std::views::take(3)
    std::span slice = std::span(list).subspan(0, 3); // exclusive
    int most_common_ids = 1;
    for (auto &&x : slice)
    {
        most_common_ids *= std::stoi(x.id);
    }
    std::cout << most_common_ids << '\n';

    int least_common_ids = 1;
    auto offset = list.size() > 3 ? list.size() - 3 : 0;      // in case there are fewer then 3 elements
    for (auto &&x : list | std::views::drop(list.size() - 3)) // | std::views::take(3)) <- take is not needed since only 3 elements remain
    // it's idiomatic; it takes a count not an index
    // so it's really intuitive to use
    {
        least_common_ids *= stoi(x.id);
    }
    std::cout << least_common_ids << "\n";

    return 0;
}