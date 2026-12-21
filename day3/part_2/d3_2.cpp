#include <stdio.h>
#include <iostream>
#include <vector>
#include <fstream>

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << "<filename>\n";
        exit(EXIT_FAILURE);
    }
    std::ifstream file(argv[1]);
    std::string line;

    std::vector<std::vector<bool>> stacks = {};
    std::vector<std::vector<int>> squareIndices = {};
    int idx = 0;

    while (std::getline(file, line))
    {
        stacks.push_back(std::vector<bool>());
        stacks[idx].resize(line.size());
        squareIndices.emplace_back(std::vector<int>());

        for (int i = 0; i < line.size(); ++i)
        {
            if (line[i] == '#')
            {
                stacks[idx][i] = true;
                squareIndices[idx].push_back(i);
            }
            else
            {
                stacks[idx][i] = false;
            }
        }
        ++idx;
    }

    int squares = 0;
    for (int i = 0; i < squareIndices.size(); ++i)
    {
        for (int j = 0; j < squareIndices[i].size(); ++j) 
        {
            int index_1 = squareIndices[i][j];
            int searchDepth = squareIndices.size();
            for (int k = 1; k <= searchDepth; ++k)
            {
                if (i + k >= squareIndices.size()) { break;}

                for (int l = 0; l < squareIndices[i + k].size(); ++l)
                {
                    int index_2 = squareIndices[i + k][l];
                    if (index_2 > index_1) { continue;}

                    int yDiff = k;
                    int xDiff = index_1 - index_2;

                    if (xDiff < 0)
                    {
                        xDiff = -xDiff;
                    } 

                    int index_3_first = i + xDiff;
                    int index_4_first = i + k + xDiff;
                    int index_3_second;
                    int index_4_second;

                    if (index_1 > index_2)
                    {
                        index_3_second = index_1 + yDiff;
                        index_4_second = index_2 + yDiff;
                    }
                    else
                    {
                        index_3_second = index_1 - yDiff;
                        index_4_second = index_2 - yDiff;
                    }

                    int stacksMaxIdx = stacks.size();
                    int stackMaxIdx = stacks[i].size();

                    if (index_3_first >= stacksMaxIdx || index_3_first < 0 ||
                            index_3_second >= stackMaxIdx || index_3_second < 0 ||
                            index_4_first >= stacksMaxIdx || index_4_first < 0 ||
                            index_4_second >= stackMaxIdx || index_4_second < 0)
                    {
                        continue;
                    }

                    if (stacks[index_3_first][index_3_second] &&
                            stacks[index_4_first][index_4_second])
                    {
                        ++squares;
                    }
                }
            }
        }
    }

    std::cout << "Squares: " << squares << '\n');
    
    return 0;
}

