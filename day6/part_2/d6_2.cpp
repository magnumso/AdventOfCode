#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <limits>

using Graph = std::vector<std::vector<int>>;
using Distances = std::vector<int>;

struct Coordinates
{
    int x;
    int y;
};

Graph parseInput(std::ifstream &file);
std::vector<int> findCorners(Graph &graph);
Distances distancesFromCorner(Graph &graph, int cornerID);
Coordinates getCoords(const Distances &distA, const Distances &distB, int id, int distanceX);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << " <filename>\n";
        exit(EXIT_FAILURE);
    }

#ifdef TEST
    int targetID = 7;

     Coordinates id1 = {11, 20};
     Coordinates id2 = {10, 22};
     Coordinates id3 = {12, 20};
#else
    int targetID = 2026;

     Coordinates id1 = {47, 30};
     Coordinates id2 = {29, 59};
     Coordinates id3 = {56, 35};
#endif

    std::ifstream file(argv[1]);
    if (!file)
    {
        std::cerr << "Could not open " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    Graph graph = parseInput(file);
    auto corners = findCorners(graph);

    std::unordered_map<int, Distances> distances;
    for (int corner : corners)
    {
        distances.emplace(corner, distancesFromCorner(graph, corner));
    }

    for (int cornerA : corners)
    {
        auto &distA = distances.at(cornerA);
        int minDist = std::numeric_limits<int>::max();
        for (int candidate : corners)
        {
            if (distA[candidate] > 0 && distA[candidate] < minDist)
            {
                minDist = distA[candidate];
            }
        }

        for (int cornerB : corners)
        {
            if (distA[cornerB] != minDist)
            {
                continue;
            }

            auto &distB = distances.at(cornerB);
            auto coords1 = getCoords(distA, distB, 1, minDist);
            int offsetX = id1.x - coords1.x;
            int offsetY = id1.y - coords1.y;

            auto translated = [&](int id) {
                auto coords = getCoords(distA, distB, id, minDist);
                coords.x += offsetX;
                coords.y += offsetY;
                return coords;
            };

            Coordinates coords2 = translated(2);
            Coordinates coords3 = translated(3);

            if (coords2.x == id2.x && coords2.y == id2.y &&
                coords3.x == id3.x && coords3.y == id3.y)
            {
                auto target = translated(targetID);
                std::cout << target.x << "," << target.y << '\n';
                return 0;
            }
        }
    }

    std::cerr << "No matching orientation for " << argv[1]
              << ". Check that the input matches the build (-DTEST for test.txt only).\n";
    return EXIT_FAILURE;
}

Graph parseInput(std::ifstream &file)
{
    Graph graph;
    std::string line;
    while (std::getline(file, line))
    {
        char c;
        std::size_t j = 0;
        std::string idxString;

        while ((c = line[j++]) != '-')
        {
            idxString += c;
        }

        int idx = std::stoi(idxString);

        if (graph.size() <= static_cast<std::size_t>(idx))
        {
            graph.resize(idx + 1);
        }

        for (std::size_t i = j; i < line.size(); ++i)
        {
            if (line[i] == ',') { continue;}
            
            std::string valString;
            while(i < line.size() && (c = line[i]) != ',')
            {
                valString += c; 
                ++i;
            }

            int val = std::stoi(valString);
            graph[idx].push_back(val);

            if (graph.size() <= static_cast<std::size_t>(val))
            {
                graph.resize(val + 1);
            }

            bool s = false;
            for (auto &v : graph[val])
            {
                if (v == idx)
                {
                    s = true;
                    break;
                }
            }

            if (!s)
            {
                graph[val].push_back(idx);
            }
        }
    }
    return graph;
}

Coordinates getCoords(const Distances &distA, const Distances &distB, int id, int distanceX)
{
    Coordinates coords;
    coords.y = (distA[id] + distB[id] - distanceX) / 2;
    coords.x = distA[id] - coords.y;

    return coords;
}

std::vector<int> distancesFromCorner(Graph &graph, int cornerID)
{
    int node = 0;
    std::queue<int> queue;
    std::vector<int> distances(graph.size(), -1);
    distances[cornerID] = 0;

    queue.push(cornerID); 
    while (!queue.empty())
    {
        node = queue.front();
        queue.pop();

        for (int n : graph[node])
        {
            if (distances[n] == -1)
            {
                queue.push(n);
                distances[n] = distances[node] + 1;
            }
        }
    }

    return distances;
}

std::vector<int> findCorners(Graph &graph)
{
    std::vector<int> corners;
    for (std::size_t i = 0; i < graph.size(); ++i)
    {
        if (graph[i].size() == 2)
        {
            corners.push_back(i);
        }
    }
    return corners;
}

