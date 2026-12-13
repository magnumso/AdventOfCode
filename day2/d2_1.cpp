#include <stdio.h>

//#define FILEPATH "./test.txt"
//#define FILEPATH "./input.txt"
#define FILEPATH "./output.txt"

int main()
{
    FILE *fs = fopen(FILEPATH, "r");
    char path[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

    char c;
    size_t idx = 0;
    size_t count = 0;
    while ((c = fgetc(fs)) != '\n')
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
    printf("Count: %lu\n", count);

    return 0;
}
