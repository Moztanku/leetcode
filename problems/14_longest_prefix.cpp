#include <cstdint>

#include <string>
#include <vector>
#include <ranges>
#include <algorithm>

#include "runner.hpp"

auto solution(std::vector<std::string> strs) -> std::string {
    std::string prefix{strs.at(0)};

    for (const std::string& str : strs | std::views::drop(1))
    {
        for (int i{0}; i < prefix.size(); i++) {
            if (i > str.size()) {
                prefix = prefix.substr(0, str.size());
                break;
            }

            if (prefix[i] != str[i]) {
                prefix = prefix.substr(0, i);
                break;
            }
        }
    }

    return prefix;
}

Runner runner{solution};
