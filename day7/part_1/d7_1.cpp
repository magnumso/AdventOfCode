#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>

struct Coordinates
{
    int x;
    int y;
};

struct DistanceFrom
{
    std::string location;
    Coordinates distance;
};

struct Between
{
    std::string locationA;
    std::string locationB;
};

struct Location
{
    std::string location;
    Coordinates at;
    Between between;
    DistanceFrom distanceFrom;
    bool resolved = false;
};

using Map = std::unordered_map<std::string, Location>;

std::string getWord(std::string &line, int &idx, char delim);
void parseInput(char *filename, Map &map);
void printMap(Map &map);
void updateMap(Map &map, std::vector<std::string> &locationsLeft);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << " <filename>\n";
        exit(EXIT_FAILURE);
    }

    Map map;
    parseInput(argv[1], map);

    std::vector<std::string> locationsLeft;
    updateMap(map, locationsLeft);
    while(!locationsLeft.empty())
    {
        auto oldSize = locationsLeft.size();
        updateMap(map, locationsLeft);
        auto newSize = locationsLeft.size();

        if (oldSize == newSize)
        {
            break;
        }
    }

    auto shovel = map.find("SHOVEL");
    std::cout << "Shovel location: (" 
        << shovel->second.at.x << "," 
        << shovel->second.at.y << ")\n";

    auto X = map.find("X");
    std::cout << "X location: (" 
        << X->second.at.x << "," 
        << X->second.at.y << ")\n";


    return 0;
}

void updateMap(Map &map, std::vector<std::string> &locationsLeft)
{
    locationsLeft.clear();

    for (auto &[name, loc] : map)
    {
        if (loc.resolved)
        {
            continue;
        }
        if (!loc.between.locationA.empty() &&
                !loc.between.locationB.empty())
        {
            auto locA = map.find(loc.between.locationA);
            auto locB = map.find(loc.between.locationB);

            if (locA != map.end() && locB != map.end() && 
                    locA->second.resolved && locB->second.resolved)
            {

                loc.at.x = (locA->second.at.x + locB->second.at.x) / 2;
                loc.at.y = (locA->second.at.y + locB->second.at.y) / 2;
                loc.resolved = true;
            }
        }
        else if (!loc.distanceFrom.location.empty())            
        {
            auto base = map.find(loc.distanceFrom.location);

            if (base != map.end() && base->second.resolved)
            {
                loc.at.x = base->second.at.x + loc.distanceFrom.distance.x;
                loc.at.y = base->second.at.y + loc.distanceFrom.distance.y;
                loc.resolved = true;
            }
        }
        if (!loc.resolved) 
        {
            locationsLeft.push_back(name);
        }
    }
}

void printMap(Map &map)
{
    for (auto &val : map)
    {
        std::cout << "location: " << val.second.location << '\n';

        std::cout << "at: (" << val.second.at.x << ',' << val.second.at.y << ")\n";

        std::cout << "between: " 
            << val.second.between.locationA << " and " 
            << val.second.between.locationB << '\n';

        std::cout << "distanceFrom: " 
            << val.second.distanceFrom.location 
            << " (" << val.second.distanceFrom.distance.x 
            << ',' << val.second.distanceFrom.distance.y << ")\n"; 
    std::cout << '\n';
    }
}

std::string getWord(std::string &line, int &idx, char delim)
{
    size_t size = line.size();
    std::string str;

    if (idx >= size)
    {
        return "\0";
    }
    while (line[idx] == ' ')
    {
        ++idx;
    }

    while ((line[idx] != delim) && (idx < size))
    {
        str += line[idx];
        ++idx;
    }

    return str;
}

void parseInput(char *filename, Map &map)
{
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line))
    {
        std::string location;
        std::string command;
        int i = 0;

        location = getWord(line, i, ' ');
        getWord(line, i, ' ');   // skip "is"
        command = getWord(line, i, ' ');

        if (command == "at")
        {
            std::string x = getWord(line, i, ',');
            ++i;   // skip ","
            std::string y = getWord(line, i, ' ');

            auto &ref = map[location];
            ref.location = location;
            ref.at.x = std::stoi(x);
            ref.at.y = std::stoi(y);
            ref.resolved = true;
        }

        else if (command == "between")
        {
            std::string locationA = getWord(line, i, ' ');
            getWord(line, i, ' '); // Skip and
            std::string locationB = getWord(line, i, ' ');

            auto &ref = map[location];
            ref.location = location;
            ref.between.locationA = locationA;
            ref.between.locationB = locationB;
        }

        else 
        {
            int idx = 0;
            if (command[idx] == '+')
            {
                ++idx; 
            }
            std::string x = getWord(command, idx, ',');

            while ((command[idx] == ',') || (command[idx] == '+')) { ++idx;}

            std::string y = getWord(command, idx, ' ');
            getWord(line, i, ' ');  // skip "from"
            std::string from = getWord(line, i, ' ');

            auto &ref = map[location];
            ref.location = location;
            ref.distanceFrom.location = from;
            ref.distanceFrom.distance.x = std::stoi(x);
            ref.distanceFrom.distance.y = std::stoi(y);
        }
    }
}

