#include "runner.hpp"

auto maxProfit(std::vector<int> prices) -> int {
    int profit{0};

    for (size_t i{1}; i < prices.size(); i++) {
        if (prices[i] > prices[i - 1]) {
            profit += prices[i] - prices[i - 1];
        }
    }

    return profit;
}

Runner runner{maxProfit};
