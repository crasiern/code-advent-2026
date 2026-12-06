#include <iostream>
#include <map>
#include <string>
#include <fstream>

int get_distance(int last_pos, int new_pos);
std::string merge_sort(std::string input);
int size_maxer(char lh, char rh);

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
   //std::string input = "vrvbvg";

    input = merge_sort(input);
   // std::cout << input << "\n";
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

std::string merge_sort(std::string input)
{
    if (input.size() <= 1)
        return input;
    
    std::string l_half = merge_sort(input.substr(0,input.size()/2));
    std::string r_half = merge_sort(input.substr(input.size()/2));

    std::string combo_string = "";

    int l_counter = 0, r_counter = 0;

    while (l_counter < l_half.size() && r_counter < r_half.size())
    {
        if (size_maxer(l_half[l_counter], r_half[r_counter]) == 0)
        {
            combo_string += l_half[l_counter];
            l_counter++;
        }
        else
        {
            combo_string += r_half[r_counter];
            r_counter++;
        }
    }

    combo_string += l_half.substr(l_counter);
    combo_string += r_half.substr(r_counter);
    return combo_string;
}

int size_maxer(char lh, char rh)
{
    int start_pos = 0;
    if (colourMap[lh] == start_pos) 
    {
        return 0;
    }
    if (colourMap[rh] == start_pos) 
    {
        return 1;
    }
    if (colourMap[lh] >= colourMap[rh])
    {
        return 0;
    }

    return 1;
}

