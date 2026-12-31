#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using Board = std::vector<std::vector<char>>;

enum Dir { UP = 1, RIGHT = 2, DOWN = 4, LEFT = 8 };

Board createBoard(char *filename, int &missing);
void updateBoard(Board &board, int &missing);
void printBoard(Board &board);
int connections(char c);
int traceTime(char c);
int64_t calculateTime(Board &board);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage: " << argv[0] << " <filename>\n";
        exit(EXIT_FAILURE);
    }

    int missing = 0;
    Board board = createBoard(argv[1], missing);

    /*
    std::cout << "Before\n";
    printBoard(board);
    std::cout << '\n';
    */
    for(;;)
    {
        int prev = missing;
        updateBoard(board, missing);

        if (missing == prev) break;
    }
    /*
    std::cout << "After\n";
    printBoard(board);
    */

    int64_t sum = calculateTime(board);
    std::cout << sum << '\n';

    return 0;
}

int64_t calculateTime(Board &board)
{
    int sizeY = board.size();
    int sizeX = board[0].size();

    int64_t sum = 0;
    for (int y = 0; y < sizeY; ++y)
    {
        for (int x = 0; x < sizeX; ++x)
        {
            char c = board[y][x];
            if (c == '.' || c == '#') continue;

            int base = traceTime(c);

            int fromLeft = x * 1000;
            int fromTop = y;

            sum += base * (1 + fromTop + fromLeft);
        }
    }
    return sum;
}

int traceTime(char c)
{
    switch (c)
    {
      case '|': return 2;
      case '-': return 3;
      case 'F': return 5;
      case '7': return 7;
      case 'L': return 11;
      case 'J': return 13;
      default:  return 0;
    }
}

int connections(char c)
{
    switch (c)
    {
      case '|': return UP | DOWN;
      case '-': return LEFT | RIGHT;
      case 'F': return DOWN | RIGHT;
      case '7': return DOWN | LEFT;
      case 'L': return UP | RIGHT;
      case 'J': return UP | LEFT;
      default:  return 0;
    }                                                                                 
} 

void updateBoard(Board &board, int &missing)
{
    int directions[] = {UP, RIGHT, DOWN, LEFT};
    int directionX[] = {0, 1, 0, -1};
    int directionY[] = {-1, 0, 1, 0};

    int sizeY = board.size();
    int sizeX = board[0].size();

    for (int y = 0; y < sizeY; ++y)
    {
        for (int x = 0; x < sizeX; ++x)
        {
            if (board[y][x] != '.')
            {
                continue;
            }

            int valid = 0;
            int invalid = 0;

            for (int d = 0; d < 4; ++d)
            {
                int neighborX = x + directionX[d];
                int neighborY = y + directionY[d];

                if (neighborX >= sizeX || neighborX < 0 || neighborY >= sizeY || neighborY < 0)
                {
                    invalid |= directions[d];
                    continue;
                }

                char neighbor = board[neighborY][neighborX];
                if (neighbor == '.') continue;

                int opposite = directions[(d + 2) % 4];
                if (connections(neighbor) & opposite)
                {
                    valid |= directions[d];
                }
                else
                {
                    invalid |= directions[d];
                }
            }

            int numValid = 0;
            char trace = '.';
            for (char p : {'|', '-', 'F', '7', 'L', 'J'})
            {
                int c = connections(p);
                if ((c & valid) == valid && (c & invalid) == 0)
                {
                    trace = p;
                    ++numValid;
                }
            }

            if (numValid == 1)
            {
                board[y][x] = trace;
                --missing;
            }
        }
    }
}

Board createBoard(char *filename, int &missing)
{
    Board board;

    std::ifstream file(filename);
    std::string line;
    int y = 0;

    while (std::getline(file, line))
    {
        board.push_back({});

        for (int x = 0; x < line.size(); ++x)
        {
            board[y].push_back(line[x]);

            if (line[x] == '.')
            {
                ++missing;
            }
        }
        ++y;
    }
    return board;
}

void printBoard(Board &board)
{
    for (auto &line : board)
    {
        for (auto &elem : line)
        {
            std::cout << elem;
        }
        std::cout << '\n';
    }
}

