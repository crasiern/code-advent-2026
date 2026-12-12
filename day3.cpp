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
std::vector<std::string> tree_map;

int sqr_finder(xy_pair vertex1, xy_pair vertex2, int x_bound, int y_bound);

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

    for (int y = 0; y < y_bound; y++)
    {
        for (int x = 0; x < x_bound; x++)
        {
            if (tree_map[y][x] == TREE_CHAR)
                coords.push_back({x,y});
        }
    }

    int square_counter = 0;

    int x_2, y_2, dx, yx;
    for (int i = 0; i < coords.size(); i++)
    {
        int x_1 = coords[i].x_coord;
        int y_1 = coords[i].y_coord;

        for (int j = 0; j < coords.size(); j++)
        {
            if (i == j)
                continue;
            int x_2 = coords[j].x_coord;
            int y_2 = coords[j].y_coord;
            int dx = x_2 - x_1;
            int dy = y_2 - y_1;
            if (dx <= 0 || dy < 0)
                continue;
            square_counter += sqr_finder({x_2 - dy, y_2 + dx}, {x_1 - dy, y_1 + dx}, x_bound, y_bound);
        }

    }
    
    std::cout << "The numer of squares is: " << square_counter << "\n";
    return 0;
}

int sqr_finder(xy_pair vertex1, xy_pair vertex2, int x_bound, int y_bound)
{
    if (!(vertex1.x_coord < x_bound && vertex1.y_coord < y_bound)
        ||  !(vertex2.x_coord < x_bound && vertex2.y_coord < y_bound))
        {
            return 0;
        }

    int vertex_count = 0;
    for (xy_pair vert : coords)
    {
        if ((vert.x_coord == vertex1.x_coord && vert.y_coord == vertex1.y_coord) 
        || (vert.x_coord == vertex2.x_coord && vert.y_coord == vertex2.y_coord))
            vertex_count++;
        if (vertex_count > 1)
            return 1;
    }

    return 0;
}