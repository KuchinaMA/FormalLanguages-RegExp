#include "regex_solver.hpp"
#include <stdexcept>
#include <stack>

void validate_regex(const std::string& regex) {
    if (regex.empty()) {
        throw std::runtime_error("Empty regex string");
    }
    
    int balance = 0;
    for (size_t i = 0; i < regex.size(); i++) {
        char c = regex[i];
        if (c == 'a' || c == 'b' || c == 'c' || c == '1') {
            balance++;
        } else if (c == '.' || c == '+') {
            if (balance < 2) {
                throw std::runtime_error("Not enough operands for operator '" + std::string(1, c) + "' at position " + std::to_string(i));
            }
            balance--;
        } else if (c == '*') {
            if (balance < 1) {
                throw std::runtime_error("Not enough operands for operator '*' at position " + std::to_string(i));
            }
        } else {
            throw std::runtime_error("Invalid character '" + std::string(1, c) + "' at position " + std::to_string(i));
        }
    }
    if (balance != 1) {
        throw std::runtime_error("Invalid RPN expression");
    }
}

Language make_symbol(char c, char target_letter) {
    Language lang;
    lang.has_empty = (c == '1');
    if (c == target_letter) {
        lang.counts = {1};
    } else if (c != '1') {
        lang.counts = {0};
    } else {
        lang.counts = {0};
    }
    return lang;
}

Language concat_languages(const Language& a, const Language& b) {
    
    Language result;
    result.has_empty = a.has_empty && b.has_empty;

    for (int count_a : a.counts) {
        for (int count_b : b.counts) {
            result.counts.insert(count_a + count_b);
        }
    }

    if (a.has_empty) {
        for (int count_b : b.counts) {
            result.counts.insert(count_b);
        }
    }

    if (b.has_empty) {
        for (int count_a : a.counts) {
            result.counts.insert(count_a);
        }
    }
    
    return result;
}

Language unite_languages(const Language& a, const Language& b) {
    
    Language result;
    result.has_empty = a.has_empty || b.has_empty;
    result.counts = a.counts;
    for (int count_b : b.counts) {
        result.counts.insert(count_b);
    }
    return result;
}

Language star_language(const Language& a, int target_count) {
    
    Language result;
    result.has_empty = true;
    result.counts = {0};
    
    for (int count : a.counts) {
        result.counts.insert(count);
    }
    
    bool changed;
    int iterations = 0;
    do {
        changed = false;
        std::set<int> new_counts;
        
        for (int count1 : result.counts) {
            for (int count2 : a.counts) {
                int new_count = count1 + count2;
                if (result.counts.find(new_count) == result.counts.end() && new_count <= target_count + 10) {
                    new_counts.insert(new_count);
                    changed = true;
                }
            }
        }
        
        for (int count : new_counts) {
            result.counts.insert(count);
        }
        
        iterations++;
    } while (changed && iterations < 20);
    
    return result;
}

bool solve_regex(const std::string& regex, char target_letter, int target_count) {
    
    validate_regex(regex);

    if (target_count < 0) {
        throw std::runtime_error("Number must be non-negative");
    }
    
    std::stack<Language> stack;
    
    for (char c : regex) {
        if (c == 'a' || c == 'b' || c == 'c' || c == '1') {
            stack.push(make_symbol(c, target_letter));
        } else if (c == '.') {
            if (stack.size() < 2) throw std::runtime_error("Not enough operands for concatenation");
            Language right = stack.top(); stack.pop();
            Language left = stack.top(); stack.pop();
            stack.push(concat_languages(left, right));
        } else if (c == '+') {
            if (stack.size() < 2) throw std::runtime_error("Not enough operands for union");
            Language right = stack.top(); stack.pop();
            Language left = stack.top(); stack.pop();
            stack.push(unite_languages(left, right));
        } else if (c == '*') {
            if (stack.size() < 1) throw std::runtime_error("Not enough operands for star");
            Language inner = stack.top(); stack.pop();
            stack.push(star_language(inner, target_count));
        }
    }
    
    if (stack.size() != 1) {
        throw std::runtime_error("Invalid evaluation");
    }
    
    return stack.top().counts.find(target_count) != stack.top().counts.end();
}