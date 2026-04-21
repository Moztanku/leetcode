#include <cstdint>

#include <print>
#include <string>
#include <vector>
#include <ranges>
#include <algorithm>

#include "runner.hpp"

auto isValid(std::string s) -> bool {
    std::string paren = "";

    for (const char c : s) {
        if (c == ')' || c == '}' || c == ']') {
            if (paren.empty())
                return false;

            const char back = paren.back();
            const char expected =
                c == ')' ? '(' :
                c == '}' ? '{' :
                           '[' ;
            
            if (back != expected) {
                return false;
            }

            paren.pop_back();
        } else {
            paren += c;
        }
    }


    return paren == "";
}

Runner runner{isValid};
