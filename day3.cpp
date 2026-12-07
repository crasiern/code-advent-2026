#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#define TREE_CHAR '#'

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
                square_counter += sqr_finder(x, y, x_bound, y_bound);
        }
    }
    
    std::cout << "The numer of squares is: " << square_counter << "\n";
    return 0;
}

int sqr_finder(int x_pos, int y_pos, int x_bound, int y_bound)
{
    int sqr_count = 0; 
    for (int i = y_pos + 1; i < y_bound; i++)
    {
        if (tree_map[i][x_pos] == TREE_CHAR)
        {
            int x_pos_prime = x_pos + i - y_pos;
            if (x_pos_prime >= x_bound)
                continue;

            if (tree_map[y_pos][x_pos_prime] != TREE_CHAR)
                continue;

            if (tree_map[i][x_pos_prime] == TREE_CHAR)
                sqr_count++;
        }
    }
    return sqr_count;
}