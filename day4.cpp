#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#define MAGIC_CHAR '?'

int code_cracker(std::string code);
std::string get_next_instructions(int raw_instructions);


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

int code_cracker(std::string code)
{
    std::vector<char> possible_instructions;
    for (int i = 0; i < code.size(); i++)
    {
        if (code[i] != MAGIC_CHAR && std::find(possible_instructions.begin(), possible_instructions.end(), code[i]) == possible_instructions.end())
            possible_instructions.push_back(code[i]);
    }
    
    int min_len = possible_instructions.size();
    int max_len = code.size();

    std::string instruct_attempt(possible_instructions.begin(), possible_instructions.end());
    std::cout << instruct_attempt << "\n";


//instruct_attempt += (j > instruct_attempt.size()) ? get_next_instructions(j - instruct_attempt.size()) : "";



    return 0;
}

std::string get_next_instructions(int raw_instructions)
{
    std::string instruct_attempt{MAGIC_CHAR};
    while (instruct_attempt.size() < raw_instructions)
    {
        instruct_attempt += MAGIC_CHAR;
    }
    return instruct_attempt;
}


