#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>

void findEdges(std::vector<std::vector<int>> &adjList, std::vector<int> &edges);
int multiSourceBFS(std::vector<std::vector<int>> &adjList, std::vector<int> &edges);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << "filename>\n";
        exit(EXIT_FAILURE);
    }

    std::ifstream file(argv[1]);
    std::string line;

    std::vector<std::vector<int>> adjList;

    while (std::getline(file, line))
    {
        char c;
        int j = 0;
        std::string idxString;

        while ((c = line[j++]) != '-')
        {
            idxString += c;
        }

        int idx = std::stoi(idxString);

        if (adjList.size() <= idx)
        {
            adjList.resize(idx + 1);
        }

        for (int i = j; i < line.size(); ++i)
        {
            if (line[i] == ',') { continue;}
            
            std::string valString;
            while(i < line.size() && (c = line[i]) != ',')
            {
                valString += c; 
                ++i;
            }

            int val = std::stoi(valString);
            adjList[idx].push_back(val);

            if (adjList.size() <= val)
            {
                adjList.resize(val + 1);
            }

            bool s = false;
            for (auto &v : adjList[val])
            {
                if (v == idx)
                {
                    s = true;
                    break;
                }
            }

            if (!s)
            {
                adjList[val].push_back(idx);
            }
        }
    }

    std::vector<int> edges;
    findEdges(adjList, edges);

    int middle = multiSourceBFS(adjList, edges);

    std::cout << middle << '\n';

    return 0;
}

void findEdges(std::vector<std::vector<int>> &adjList, std::vector<int> &edges)
{
    for (int i = 0; i < adjList.size(); ++i)
    {
        if (adjList[i].size() < 4)
        {
            edges.push_back(i);
        }
    }
}

int multiSourceBFS(std::vector<std::vector<int>> &adjList, std::vector<int> &edges)
{
    int node = 0;
    std::queue<int> queue;
    std::vector<bool> visited(adjList.size(), false);

    for (int i = 0; i < edges.size(); ++i)
    {
        queue.push(edges[i]);
        visited[edges[i]] = true;
    }
    
    while (!queue.empty())
    {
        node = queue.front();
        queue.pop();

        for (int n : adjList[node])
        {
            if (!visited[n])
            {
                queue.push(n);
                visited[n] = true;
            }
        }
    }
    return node;
}
