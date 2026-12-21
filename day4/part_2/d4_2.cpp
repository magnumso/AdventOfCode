#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[1] << "<filename>\n";
        exit(EXIT_FAILURE);
    }

    std::ifstream fileIn(argv[1]);
    std::string line;
    std::string output;

    while (std::getline(fileIn, line))
    {
        output += line;
    }

    std::ofstream fileOut("output.txt");
    if (fileOut.is_open())
    {
        fileOut << output << '\n';
        fileOut.close();
    }
}
