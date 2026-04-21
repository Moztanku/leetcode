#include "runner.hpp"

auto maxProfit2(std::vector<int> prices) -> int {
    // std::vector<int> profits{};

    // int currentProfit{0};
    // int lowestCurrent = prices.empty() ? 0 : prices[0];
    // int max = *std::max_element(prices.begin(), prices.end());

    // for (size_t i{1}; i < prices.size(); i++) {
    //     if (prices[i] < lowestCurrent) {
    //         lowestCurrent = prices[i];
    //         profits.push_back(currentProfit);
    //         currentProfit = 0;
    //         // profits.push_back(currentProfit);
    //         // currentProfit = 0;
    //     } else {
    //         currentProfit += prices[i] - prices[i - 1];
    //     }
    // }

    // profits.push_back(currentProfit);

    // std::sort(profits.begin(), profits.end());

    // std::println("{}", profits);

    // if (profits.size() == 1)
    // {
    //     return profits[0];
    // } else {
    //     return profits[profits.size() - 1] + profits[profits.size() - 2];
    // }

    std::vector<std::pair<int, int>> profits{};

    int p1{};
    int p2{};

    
}

Runner runner{maxProfit2};
