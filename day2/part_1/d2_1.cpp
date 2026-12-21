#include <iostream>
#include <fstream>

int main(int argc, char **argv)
{
    char path[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::ifstream file(argv[1]);
    std::string line;

    char c;
    size_t idx = 0, count = 0;
    while ((c = file.get()) != '\n')
    {
        if (path[idx] == c)
        {
            count += 6;
        }
        else
        {
            while (path[idx] != c)
            {
                idx = ++idx % 6;
                count++;
            }
        }
    }
    std::cout << "Count: " << count << '\n';

    return 0;
}
