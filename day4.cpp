#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#define MAGIC_CHAR '?'

int code_cracker(std::string bar_code);
void shift_error_chars(std::string &current_string, std::string possible_strings, std::vector<int> error_index_list);
char get_next_char(char c, std::string possible_strings);
std::vector<int> get_error_index_list(std::string bar_code, std::string print_instructions);

int main()
{
    std::ifstream inf{"day4input.txt"};

    if (!inf)
    {
        std::cerr << "Error with file\n";
        return 1;
    }

    int instruction_count = 0;

    std::string input{};
    char white_space = '\n';
    std::string barcode = "";
    while (std::getline(inf, input))
    {
        barcode += input;
    }
    barcode.erase(std::remove(barcode.begin(), barcode.end(), '\n'), barcode.end());
    std::cout << barcode.size() << "\n";
    instruction_count += code_cracker(barcode);
    std::cout << "Total number of required instructions is: " << instruction_count << "\n";

    return 0;
}

int code_cracker(std::string bar_code)
{
    std::vector<char> possible_instructions_list;
    for (int i = 0; i < bar_code.size(); i++)
    {
        if (bar_code[i] != MAGIC_CHAR && std::find(possible_instructions_list.begin(), possible_instructions_list.end(), bar_code[i]) == possible_instructions_list.end())
            possible_instructions_list.push_back(bar_code[i]);
    }

    std::string possible_instructions(possible_instructions_list.begin(), possible_instructions_list.end());
    std::string instruct_attempt = possible_instructions;

    if (possible_instructions == "")
        return 1;

    std::cout << "Possible Instructions: " << possible_instructions << "\n";

    for (;;)
    {
        if (instruct_attempt.size() > bar_code.size())
            break;
        
        for (int i = 0; i < bar_code.size() * 2; i++)
        {
            std::vector<int> error_index = get_error_index_list(bar_code, instruct_attempt);
            if (error_index.size() == 0)
                return instruct_attempt.size();
            shift_error_chars(instruct_attempt, possible_instructions, error_index);
        }
        instruct_attempt += possible_instructions[0];
        std::cout << "New size: " << instruct_attempt.size() << "\n";
    }
    std::cout << bar_code << "\n";
    return -999;
}

void shift_error_chars(std::string &current_string, std::string possible_strings, std::vector<int> error_index_list)
{
    for (int i : error_index_list)
    {
        current_string[i] = get_next_char(current_string[i], possible_strings);
    }
}

char get_next_char(char c, std::string possible_strings)
{
    for (int i = 0; i < possible_strings.size() - 1; i++)
    {
        if (c == possible_strings[i])
            return possible_strings[i + 1];
    }
    // if not in for loop, then last char in string, therefore next char is the first char
    return possible_strings[0];
}

std::vector<int> get_error_index_list(std::string bar_code, std::string print_instructions)
{
    std::vector<int> error_index_list;

    for (int i = 0; i < print_instructions.size(); i++)
    {
        int char_index = i;
        while (char_index < bar_code.size())
        {
            if (print_instructions[i] != bar_code[char_index] && bar_code[char_index] != MAGIC_CHAR)
            {
                error_index_list.push_back(i);
                break;
            }
                

            char_index += print_instructions.size();
        }
    }

    return error_index_list;
}




