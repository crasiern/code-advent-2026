#include <iostream>
#include <map>
#include <string>
#include <fstream>

int get_distance(int last_pos, int new_pos);

std::map<char, int> colourMap = 
{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

int main()
{
    std::ifstream inf{"day2input.txt"};

    if (!inf)
    {
        std::cerr << "Error with file\n";
        return 1;
    }

    int last_pos = 0;
    int abs_pos = 0;
    std::string input{};
    std::getline(inf, input);
    for(char i : input)
    {
        abs_pos += get_distance(last_pos, colourMap[i]);
        last_pos = colourMap[i];
        
    }

    std::cout << "Total Distance Travelled: " << abs_pos << "\n";
    return 0;
}

int get_distance(int last_pos, int new_pos)
{
    if (new_pos > last_pos)
        return new_pos - last_pos;
    
    return colourMap.size() + new_pos - last_pos;
}

