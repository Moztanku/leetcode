#include <string>
#include <unordered_map>
#include <map>

#include "runner.hpp"

auto longestSubstring(std::string str) -> int {
    int result{0};
    int current{-1};

    std::map<char, int> map;

    for (int idx{0}; idx < str.size(); idx++)
    {
        const auto f = map.find(str[idx]);

        if (f != map.end()) {
            if (current < f->second) {
                const int len = idx - current - 1;
                if (len > result) {
                    result = len;
                }

                current = f->second;
            }

            f->second = idx;
        } else {
            map[str[idx]] = idx;
        }
    }

    const int len = str.size() - current - 1;
    if (len > result) {
        result = len;
    }

    return result;
}

Runner runner{longestSubstring};
