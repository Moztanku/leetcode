#pragma once

#include <print>
#include <string>
#include <vector>
#include <cassert>
#include <string_view>

template <typename T>
struct Parser {
    auto operator()(std::string_view input) const -> T {
        assert(false && "Parser specialization missing for this type");
        return T{};
    }
};

template <typename T>
struct VectorParser {
    auto operator()(std::string_view input) const -> std::vector<T> {
        std::vector<T> result;

        int start = input.find('[') + 1;
        const int end = input.find_last_of(']');

        while (start < end) {
            int next = input.find(',' , start);

            if (next == std::string_view::npos) {
                next = input.find(']', start);
                assert(next != std::string_view::npos);
            }

            const auto elementStr = input.substr(start, next - start);
            result.push_back(Parser<T>{}(elementStr));

            start = next + 1;
        }
    
        return result;
    }
};

template <typename T>
struct Parser<std::vector<T>> : VectorParser<T> {};

struct StringParser {
    auto operator()(std::string_view input) const -> std::string {
        int start = input.find('"');
        int end = input.find_last_of('"');

        assert(
            start != std::string_view::npos &&
            end != std::string_view::npos &&
            start < end
        );

        return std::string{input.substr(start + 1, end - start - 1)};
    }
};

template <>
struct Parser<std::string> : StringParser {};

struct BoolParser {
    auto operator()(std::string_view input) const -> bool {
        int start = input.find_first_not_of(' ');
        int end = input.find_last_not_of(' ');

        assert(start != std::string_view::npos && end != std::string_view::npos);

        const std::string_view trimmed = input.substr(start, end - start + 1);

        if (trimmed == "true") {
            return true;
        } else if (trimmed == "false") {
            return false;
        } else {
            assert(false && "Invalid boolean value");
            return false;
        }
    }
};

template <>
struct Parser<bool> : BoolParser {};

struct IntParser {
    auto operator()(std::string_view input) const -> int {
        int start = input.find_first_not_of(' ');
        int end = input.find_last_not_of(' ');

        assert(start != std::string_view::npos && end != std::string_view::npos);

        const std::string_view trimmed = input.substr(start, end - start + 1);

        int result{};
        std::ignore = std::from_chars(
            trimmed.begin(),
            trimmed.end(),
            result
        );

        return result;
    }
};

template <>
struct Parser<int> : IntParser {};
