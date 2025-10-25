#pragma once

#include <string>
#include <set>

struct Language {
    bool has_empty;
    std::set<int> counts;
};

void validate_regex(const std::string& regex);
Language make_symbol(char c, char target_letter);
Language concat_languages(const Language& a, const Language& b);
Language unite_languages(const Language& a, const Language& b);
Language star_language(const Language& a, int target_count);
bool solve_regex(const std::string& regex, char target_letter, int target_count);