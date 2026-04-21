#pragma once

#include <string>
#include <iostream>

#include "parser.hpp"

auto main() -> int32_t {
    return 0;
};

template <typename TIn, typename TOut>
struct Runner {
    using Function = TOut(*)(TIn);

    Runner(Function func) {
        const std::vector<std::string> read_inputs = readInput();

        for (const auto& read_input : read_inputs) {
            const auto [str_input, str_expected] = splitInput(read_input);
            
            const TIn input = Parser<TIn>{}(str_input);
            const TOut expected = Parser<TOut>{}(str_expected);

            try {
                const TOut result = func(input);

                if (result == expected) {
                    std::println("Test passed for input: {}", str_input);
                } else {
                    std::println(
                        "Test failed for input: {}. Expected: {}, Got: {}",
                        str_input, str_expected, result
                    );
                }
            } catch (const std::exception& e) {
                std::println(
                    "Test failed for input: {}. Expected: {}, Got exception: '{}'",
                    str_input, str_expected, e.what()
                );
            }
        }
    }

    auto readInput() const -> std::vector<std::string> {
        std::vector<std::string> result;
        std::string line;

        while (std::getline(std::cin, line)) {
            if (!line.empty()) {
                result.push_back(line);
            }
        }

        return result;
    }

    auto splitInput(std::string_view input) const -> std::pair<std::string_view, std::string_view> {
        const int delimiterPos = input.find(':');

        if (delimiterPos == std::string_view::npos) {
            return {input, ""};
        }

        const auto inputPart = input.substr(0, delimiterPos);
        const auto expectedPart = input.substr(delimiterPos + 1);

        return {inputPart, expectedPart};
    }
};
