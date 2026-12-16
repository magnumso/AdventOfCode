#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>

//#define FILEPATH "./test.txt"
#define FILEPATH "./input.txt"

bool policy(const std::pair<int, int>& a, const std::pair<int, int>& b)
{
    return a.second < b.second;
}

int main()
{
    FILE *fs = fopen(FILEPATH, "r");

    std::vector<int> vec {};
    std::vector<std::pair<int, int>> dict {};

    char *lineptr = NULL;
    size_t size = 3;
    while (getline(&lineptr, &size, fs) > 0)
    {
        int val = atoi(lineptr);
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
    int idx = 0;
    printf("Three least common ID's:\n");
    for (int i = 0; i < 3; ++i)
    {
        int id = dict[idx++].first;
        printf("%d\n", id);
        sum *= id;
    }

    printf("Sum: %d\n", sum);

    return 0;
}
