#include <iostream>
#include <fstream>
#include <stdio.h>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <queue>

// input.txt
enum class Command_1 {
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

// test.txt
enum class Command_2 {
    Insert9,
    Multiply9,
    Divide2,
    Replace19,
    Oct,
    Del,
    Empty
};

#ifdef TEST
    #define calculateValue calculateValue_2
    using Command = Command_2;
#else
    #define calculateValue calculateValue_1
    using Command = Command_1;
#endif

int remove(int value);
int insert(int value, int newValue);
int replaceDigits(int value, int oldVal, int newVal);
int decToOct(int value);
int calculateValue_1(Command_1 command, int value);
int calculateValue_2(Command_2 command, int value);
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

    std::unordered_set<int> results; // add with results.insert(value)
    std::queue<int> queue;

    queue.push(0);
    results.insert(0);
    
    while (!queue.empty())
    {
        int val = queue.front();
        queue.pop();
        for (auto &cmd : commands)
        {
            int newVal = calculateValue(cmd.second, val);
            if (newVal <= 9999 && results.insert(newVal).second)
            {
                queue.push(newVal);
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

int calculateValue_1(Command_1 command, int value)
{
    switch (command)
    {
        case Command_1::Insert3:
        {
            int newVal = 3;
            return insert(value, newVal);
        }
        case Command_1::Insert2:
        {
            int newVal = 2;
            return insert(value, newVal);
        }
        case Command_1::Multiply7:
        {
            int n = 7;
            return [value](int n) {
                return value * n;
            }(n);
        }
        case Command_1::Multiply8:
        {
            int n = 8;
            return [value](int n) {
                return value * n;
            }(n);
        }
        case Command_1::Divide2:
        {
            return [value](int n) {
                return value / n;
            }(2);
        }
        case Command_1::Replace09:
        {
            int oldVal = 0;
            int newVal = 9;
            return replaceDigits(value, oldVal, newVal);
        }
        case Command_1::Replace19:
        {
            int oldVal = 1;
            int newVal = 9;
            return replaceDigits(value, oldVal, newVal);
        }
        case Command_1::Oct:
        {
            return decToOct(value);
        }
        case Command_1::Del:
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

int calculateValue_2(Command_2 command, int value)
{
    switch (command)
    {
        case Command_2::Insert9:
        {
            int newVal = 9;
            return insert(value, newVal);
        }
        case Command_2::Multiply9:
        {
            int n = 9;
            return [value](int n) {
                return value * n;
            }(n);
        }
        case Command_2::Divide2:
        {
            return [value](int n) {
                return value / n;
            }(2);
        }
        case Command_2::Replace19:
        {
            int oldVal = 1;
            int newVal = 9;
            return replaceDigits(value, oldVal, newVal);
        }
        case Command_2::Oct:
        {
            return decToOct(value);
        }
        case Command_2::Del:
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


