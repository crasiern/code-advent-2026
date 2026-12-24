#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#define MAGIC_CHAR '?'

int code_cracker(std::string bar_code);
void shift_error_chars(std::string &current_string, std::string possible_strings, std::vector<int> error_index_list);
long perm_result(int r, int n);
long factorial(int n);
char get_next_char(char c, std::string possible_strings);
std::vector<int> get_error_index_list(std::string bar_code, std::string print_instructions);
int get_error_index(char error_char, std::string print_instructions);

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
    while (std::getline(inf, input))
    {
        instruction_count += code_cracker(input);
    }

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
    }
   // std::cout << bar_code << "\n";
    return -999;
}

void shift_error_chars(std::string &current_string, std::string possible_strings, std::vector<int> error_index_list)
{
    for (int i : error_index_list)
    {
        current_string[i] = get_next_char(current_string[i], possible_strings);
    }
}

long perm_result(int r, int n)
{
    if (r == n)
        return n;
    return factorial(n) / factorial(r) * factorial(n - r);
}

long factorial(int n)
{ 
    if (n == 1)
        return 1;

    long result = factorial(n - 1);        

    result *= n;
    return result;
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
    std::string printed_code = "";
    int print_char_index = 0;
    for (int i = 0; i < bar_code.size(); i++)
    {
        if (print_char_index >= print_instructions.size())
            print_char_index = 0;
        printed_code += print_instructions[print_char_index];
        print_char_index++;
    }

    for (int i = 0; i < bar_code.size(); i++)
    {
        if (printed_code[i] != bar_code[i] && bar_code[i] != MAGIC_CHAR)
            error_index_list.push_back(get_error_index(printed_code[i], print_instructions));
    }

    return error_index_list;
}

int get_error_index(char error_char, std::string print_instructions)
{
    for (int i = 0; i < print_instructions.size(); i++)
    {
        if (print_instructions[i] == error_char)
            return i;
    }

    return -999;
}


