#include <iostream>
#include <fstream>
#include <stdio.h>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

enum Command {
    Multiply8,
    Oct,
    Replace09,
    Multiply7,
    Divide2,
    Replace19,
    Del,
    Insert3,
    Insert2,
    Empty
};

int remove(int value);
int insert(int value, int newValue);
int replaceDigits(int value, int oldVal, int newVal);
int decToOct(int value);
int calculateValue(int command, int value);
void parse(std::ifstream &file, std::string &line,
        std::unordered_map<std::string, Command> &commands);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    std::ifstream file(argv[1]);
    std::string line;
    std::unordered_map<std::string, Command> commands;

    parse(file, line, commands);
    int value = 0;
    int sum = 0;
    std::unordered_set<int> results;
    int value_1 = 0, value_2 = 0, value_3 = 0;

    for (int i = 0; i < commands.size(); ++i)
    {
        if (static_cast<Command>(i) == Empty) 
        { 
            continue;
        }

        value_1 = calculateValue(static_cast<Command>(i), value);
        for (int j = 0; j < commands.size(); ++j)
        {
            if (static_cast<Command>(j) == Empty) 
            { 
                results.insert(value_1);
                continue;
            }

            value_2 = calculateValue(static_cast<Command>(j), value_1);
            for (int k = 0; k < commands.size(); ++k)
            {
                if (static_cast<Command>(k) == Empty) 
                { 
                    results.insert(value_2);
                    continue;
                }

                value_3 = calculateValue(static_cast<Command>(k), value_2);
                results.insert(value_3);
            }
        }
    }
    for (int result : results)
    {
        sum += result;
    }
    std::cout << sum << '\n';

    return 0;
}

void parse(std::ifstream &file, std::string &line,
        std::unordered_map<std::string, Command> &commands)
{
    std::getline(file, line);

    int cmd = 0;
    for (int i = 0; i < line.size(); ++i)
    {
        if (line[i] == '[')
        {
            std::string command;
            while (line[++i] != ']')
            {
                command += line[i]; 
            }
            commands[command] = static_cast<Command>(cmd);
            ++cmd;
        }
        else if (line[i] == ' ')
        {
            continue;
        }
    }
    commands[" "] = Command::Empty; 
}

int decToOct(int value)
{
    if (value == 0)
    {
        return 0;
    }

    std::vector<int> numbs;

    while (value != 0)
    {
        numbs.push_back(value % 8);
        value /= 8;
    }

    int position = 1;
    for (int k = 0; k < (numbs.size() - 1); ++k)
    {
        position *= 10;
    }

    for (int i = (numbs.size() - 1); i >= 0; --i)  
    {
        value += (numbs[i] * position); 
        position /= 10;
    }
    return value;
}

int replaceDigits(int value, int oldVal, int newVal)
{
    std::vector<int> digits;
    do
    {
        digits.push_back(value % 10);
        value /= 10;
    } while (value > 0);

    int position = 1;
    for (int i = 0; i < digits.size(); ++i)
    {
        if (digits[i] == oldVal)
        {
            digits[i] = newVal;
        }
        position *= 10;
    }

    for (int j = (digits.size() - 1); j >= 0; --j)
    {
        position /= 10;
        value += (digits[j] * position);
    }

    return value;
}

int insert(int value, int newValue)
{
    return value * 10 + newValue;
}

int remove(int value)
{
    return value / 10;
}

int calculateValue(int command, int value)
{
    switch (command)
    {
        case Command::Insert3:
        {
            int newVal = 3;
            return insert(value, newVal);
        }
        case Command::Insert2:
        {
            int newVal = 2;
            return insert(value, newVal);
        }
        case Command::Multiply7:
        {
            int n = 7;
            return [value](int n) {
                return value * n;
            }(n);
        }
        case Command::Multiply8:
        {
            int n = 8;
            return [value](int n) {
                return value * n;
            }(n);
        }
        case Command::Divide2:
        {
            return [value](int n) {
                return value / n;
            }(2);
        }
        case Command::Replace09:
        {
            int oldVal = 0;
            int newVal = 9;
            return replaceDigits(value, oldVal, newVal);
        }
        case Command::Replace19:
        {
            int oldVal = 1;
            int newVal = 9;
            return replaceDigits(value, oldVal, newVal);
        }
        case Command::Oct:
        {
            return decToOct(value);
        }
        case Command::Del:
        {
            return remove(value);
        }
        default:
        {
            return 0;
        }
    }
    return 0;
}


