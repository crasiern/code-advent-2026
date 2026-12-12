#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#define TREE_CHAR '#'

struct xy_pair{
    int x_coord;
    int y_coord;
};

std::vector<xy_pair> coords;

int sqr_finder(int x_pos, int y_pos, int x_bound, int y_bound);

std::vector<std::string> tree_map;

int main()
{
    std::ifstream inf{"day3input.txt"};

    if (!inf)
    {
        std::cerr << "Error with file\n";
        return 1;
    }
     
    std::string input{};
    while (std::getline(inf, input))
    {
        tree_map.push_back(input);
    }

    int x_bound = tree_map[0].size();
    int y_bound = tree_map.size();
    int square_counter = 0;

    for (int y = 0; y < y_bound; y++)
    {
        for (int x = 0; x < x_bound; x++)
        {
            if (tree_map[y][x] == TREE_CHAR)
                coords.push_back({x,y});
        }
    }
    
    std::cout << "The numer of squares is: " << square_counter << "\n";
    return 0;
}

