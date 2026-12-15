#include <iostream>
#include <fstream>
#include <vector>
#include <string>


int main(int argc, char** argv)
{
    if (argc != 2)
    {
        printf("usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    std::ifstream file(argv[1]);
    std::string line;

    if (!file)
    {
        printf("Couldn't open file: %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    int idx = 0;
    std::vector<std::vector<bool>> stacks = {};
    std::vector<std::vector<std::pair<int, std::vector<int>>>> ranges = {};

    while (std::getline(file, line))
    {
        auto &stack = stacks.emplace_back();
        auto &range = ranges.emplace_back();

        stack.resize(line.size());
        for (size_t i = 0; i < line.size(); ++i)
        {
            if (line[i] == '#')
            {
                stack[i] = true;
                range.push_back({(int)i, {}});

                for (size_t j = 0; j < range.size(); ++j)
                {
                    int curr = range[j].first;
                    if (curr == i) { continue;}
                    int diff = i - curr;
                    range[j].second.push_back(diff);

                }
            }
            else
            {
                stack[i] = false;
            }
        }
        ++idx;
    }

    int squares = 0;

    for (size_t i = 0; i < stacks.size(); ++i)
    {
        auto &stack = stacks[i]; 
        auto &range = ranges[i];

        for (size_t j = 0; j < stack.size(); ++j)
        {
            if (stack[j] == true)
            {
                for (size_t k = 0; k < range.size(); ++k)
                {
                    for (size_t l = 0; l < range[k].second.size(); ++l)
                    {
                        auto& range_k_idx = range[k].first;
                        if (range_k_idx != j) { continue;}

                        auto& range_k_neighbor = range[k].second;

                        // changed from i -> j, then to range_k_index
                        int stackIndex = range_k_idx + range_k_neighbor[l]; 
                        int stacksIndex = i + range_k_neighbor[l];

                        if (stacksIndex >= stacks.size() || 
                                stackIndex >= stack.size()) { continue;}

                        if ((stacks[stacksIndex][range_k_idx] == true) &&
                                (stacks[stacksIndex][stackIndex] == true))
                        {
                            ++squares;
                        }
                    }
                }
            }
        }
    }

    printf("Squares: %d\n", squares);

    return 0;
}

