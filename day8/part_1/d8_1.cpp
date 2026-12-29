#include <iostream>
#include <fstream>
#include <string>

struct Input
{
    std::string seed;
    int start;
    int length;
};

Input parseInput(char *filename);
std::string getPassword(std::string seed, int start, int length);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << " <filename>\n";
    }

    Input input = parseInput(argv[1]);
    
    std::string pwd;
    pwd = getPassword(input.seed, input.start, input.length);

    std::cout << "Password: " << pwd << '\n';

    return 0;
}

std::string getPassword(std::string seed, int start, int length)
{
    std::string tmp;
    int idx = 0;
    while (seed.size() < start + length)
    {
        tmp.clear();
        for (int j = idx; j >= 0; --j) 
        {
            tmp += seed[idx + j];
        }
        seed += tmp;
        ++idx;
    }

    //std::cout << "seed: " << seed << '\n';;
    //std::cout << "Steps: " << idx <<'\n';

    idx = start - 1;
    std::string password;
    for (int k = 0; k < length; ++k)
    {
        password += seed[idx + k];
    }
    return password;
}

Input parseInput(char *filename)
{
    std::string line;
    std::ifstream file(filename);

    std::string seed;
    std::string startString;
    std::string lengthString;
    int start = 0;
    int length = 0;

    std::getline(file, line);
    int idx = 0;
    while (line[++idx] != ' ' && idx < line.size()) {}
    ++idx;

    while (idx < line.size())
    {
        seed += line[idx];
        ++idx;
    }

    std::getline(file, line);
    idx = 0;
    while (line[++idx] != ' ' && idx < line.size()) {}
    ++idx;
    while (line[++idx] != ' ' && idx < line.size()) {}
    ++idx;

    while (idx < line.size())
    {
        startString += line[idx];
        ++idx;
    }

    std::getline(file, line);
    idx = 0;
    while (line[++idx] != ' ' && idx < line.size()) {}
    ++idx;
    while (line[++idx] != ' ' && idx < line.size()) {}
    ++idx;

    while (idx < line.size())
    {
        lengthString += line[idx];
        ++idx;
    }

    start = std::stoi(startString);
    length = std::stoi(lengthString);

    return Input {seed, start, length};
}
