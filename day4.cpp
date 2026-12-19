#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#define MAGIC_CHAR '?'

int code_cracker(std::string bar_code);
std::vector<int> get_error_index_list(std::string bar_code, std::string print_instructions);

std::vector<std::string> code_list;

int main()
{
    std::ifstream inf{"day4input.txt"};

    if (!inf)
    {
        std::cerr << "Error with file\n";
        return 1;
    }
     
    std::string input{};
    while (std::getline(inf, input))
    {
        code_list.push_back(input);
        int test = code_cracker(input);
        std::cout << test << "\n";
    }
    return 0;
}

int code_cracker(std::string bar_code)
{
    std::vector<char> possible_instructions;
    for (int i = 0; i < bar_code.size(); i++)
    {
        if (bar_code[i] != MAGIC_CHAR && std::find(possible_instructions.begin(), possible_instructions.end(), bar_code[i]) == possible_instructions.end())
            possible_instructions.push_back(bar_code[i]);
    }
    
    int min_len = possible_instructions.size();
    int max_len = bar_code.size();

    std::string instruct_attempt(possible_instructions.begin(), possible_instructions.end());
    if (instruct_attempt == "")
        return 1;

    std::vector<int> error_index = get_error_index_list(bar_code, instruct_attempt);
    if (error_index.size() == 0)
        return instruct_attempt.size();


    return 0;
}

/*
go through instructions with code and return in a vector every index of code that does not match


*/

std::vector<int> get_error_index_list(std::string bar_code, std::string print_instructions)
{
    std::vector<int> error_index_list;
    std::string printed_code = "";
    for (int i = 0; i < bar_code.size(); i++)
    {
        for (char c : print_instructions)
        {
            printed_code += c;
        }
    }

    for (int i = 0; i < bar_code.size(); i++)
    {
        if (printed_code[i] != bar_code[i] && bar_code[i] != MAGIC_CHAR)
            error_index_list.push_back(i);
    }

    return error_index_list;
}
