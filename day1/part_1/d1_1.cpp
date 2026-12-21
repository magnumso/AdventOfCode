#include <vector>
#include <algorithm>
#include <iostream>
#include <string>
#include <fstream>

bool policy(const std::pair<int, int>& a, const std::pair<int, int>& b)
{
    return a.second < b.second;
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[1] << "<filename>\n";
        exit(EXIT_FAILURE);
    }

    std::ifstream file(argv[1]);
    std::string line;

    std::vector<int> vec {};
    std::vector<std::pair<int, int>> dict {};

    size_t size = 3;
    while (std::getline(file, line))
    {
        int val = std::stoi(line);
        vec.push_back(val);
    }
    std::sort(vec.begin(), vec.end());

    for (int i = 0; i < vec.size();)
    {
        int count = 1;
        int j = i + 1;
        while (vec[i] == vec[j])
        {
            ++count;
            ++j;
            
            if (j == vec.size()) { break;}
        }

        dict.push_back(std::make_pair(vec[i], count));
        i = j;
    }

    std::sort(dict.begin(), dict.end(), policy);

    int sum = 1;
    int idx = dict.size();
    std::cout << "Three most common ID's:\n"; 
    for (int i = 0; i < 3; ++i)
    {
        int id = dict[--idx].first;
        std::cout << id << '\n';
        sum *= id;
    }

    std::cout << "Sum: " << sum << '\n';

    return 0;
}

