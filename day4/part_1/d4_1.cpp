#include <vector>
#include <iostream>
#include <fstream>
#include <unordered_map>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    std::ifstream file(argv[1]);
    std::string line;

    int sumInstructions = 0;

    while (std::getline(file, line))
    {
        std::unordered_map<char, bool> colors = {};
        std::vector<char> barcode = {};

        for (int i = 0; i < line.size(); ++i)
        {
            auto color = line[i];
            barcode.push_back(color);

            if (line[i] == '?') { continue; }

            if (auto it = colors.find(color); it != colors.end())
            {
                continue;
            }
            else
            {
                colors.insert({color, true});
            }
        }

        int instructionLength = colors.size(); 
        std::unordered_map<int, char> indices;
        
        bool solutionFound = false;
        while(!solutionFound)
        {
            int idx = 0;
            indices.clear();
            solutionFound = true;

            for (int j = 0; j < barcode.size(); ++j)
            {
                auto color = barcode[j];
                if (color == '?') { continue;}

                idx = j % instructionLength;
                    
                if (auto it = indices.find(idx); it != indices.end()) 
                {
                    if (indices.at(idx) != color)
                    {
                        ++instructionLength;
                        solutionFound = false;
                        break;
                    }
                }

                indices.insert({idx, color});
            }
        }

        if (instructionLength == 0)
        {
            ++sumInstructions;
        }
        sumInstructions += instructionLength;

        /*
        std::vector<char> solution = {};
        solution.resize(instructionLength);

        if (instructionLength == 0)
        {
            solution.push_back('r');
        }

        for (auto it = indices.begin(); it != indices.end(); ++it)
        {
            solution[it->first] = it->second;
        }

        for (int k = 0; k < solution.size(); ++k)
        {
            if (solution[k] == '\0')
            {
                solution[k] = 'r';
            }
        }

        for (const auto& val: solution)
        {
            std::cout << val;
        }
        std::cout << '\n';
        */
    }
    std::cout <<  sumInstructions << '\n';

    return 0;
}


