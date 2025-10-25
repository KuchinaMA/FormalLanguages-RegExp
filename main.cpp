#include <iostream>
#include <string>
#include "regex_solver.hpp"

int main() {
    
    std::cout << "Enter regular expression, letter and number (e.g., 'ab+ a 1'):\n";
    
    std::string input;
    std::getline(std::cin, input);
    
    try {
        size_t first_space = input.find(' ');
        size_t second_space = input.find(' ', first_space + 1);
        
        if (first_space == std::string::npos || second_space == std::string::npos) {
            throw std::runtime_error("Invalid input format. Expected: REGEX LETTER NUMBER");
        }
        
        std::string regex = input.substr(0, first_space);
        std::string letter_str = input.substr(first_space + 1, second_space - first_space - 1);
        std::string count_str = input.substr(second_space + 1);
        
        if (letter_str.length() != 1 || (letter_str[0] != 'a' && letter_str[0] != 'b' && letter_str[0] != 'c')) {
            throw std::runtime_error("Letter must be 'a', 'b' or 'c'");
        }
        
        int k;
        try {
            k = std::stoi(count_str);
            if (k < 0) throw std::runtime_error("Number must be non-negative");
        } catch (const std::exception&) {
            throw std::runtime_error("Invalid number format");
        }
        
        bool result = solve_regex(regex, letter_str[0], k);
        std::cout << (result ? "YES" : "NO") << std::endl;
        
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}