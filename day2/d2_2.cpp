#include <stdio.h>
#include <map>
#include <array>

//#define INPUT "./test.txt"
#define INPUT "./input.txt"
#define OUTPUT "./output.txt"
#define NUM_COLORS 6

char 
nextColor(std::map<char, std::map<char, int>> &distances, std::array<char,
        NUM_COLORS> colors, std::map<char, int> &count, char current);

std::map<char, std::map<char, int>> 
calcDistances(std::array<char, NUM_COLORS> colors);

int 
main()
{
    FILE *ifs = fopen(INPUT, "r");
    FILE *ofs = fopen(OUTPUT, "w+");

    std::map<char, int> count{{'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0}};

    std::array<char, NUM_COLORS> colors = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::map<char, std::map<char, int>> distances = calcDistances(colors);

    char c;
    while ((c = fgetc(ifs)) != '\n')
    {
        count[c]++;
    }

    char current = 'r';

    for (int i = 0; i < NUM_COLORS; ++i)
    {
        while (count[current] > 0)
        {
            fputc(current, ofs);
            count[current]--;
        }
        current = nextColor(distances, colors, count, current);

    }
    fputc('\n', ofs);

    return 0;
}

char 
nextColor(std::map<char, std::map<char, int>> &distances,
        std::array<char, NUM_COLORS> colors,
        std::map<char, int> &count,
        char current) 
{
    int max = 0;
    char next;
    char c;
    for (int i = 0; i < NUM_COLORS; ++i)
    {
        c = colors[i]; 
        if (count[c] > 0) 
        {
            int dist = distances[current][c]; 
            if (dist > max)
            {
                max = dist;
                next = c;
            }
        }
    }
    return next;
}


std::map<char, std::map<char, int>> 
calcDistances(std::array<char, NUM_COLORS> colors)
{
    std::map<char, std::map<char, int>> distances;

    for (int i = 0; i < NUM_COLORS; ++i)
    {
        for (int j = 0; j < NUM_COLORS; ++j)
        {
            int dist = 0;  
            int idx = i;
            if (colors[i] == colors[j])
            {
                dist = 6;
            }
            else 
            {
                while (colors[j] != colors[idx]) 
                {
                    idx = ++idx % NUM_COLORS;
                    ++dist;
                }
            }
            distances[colors[i]][colors[j]] = dist;
        } 
    }
    return distances;
}


