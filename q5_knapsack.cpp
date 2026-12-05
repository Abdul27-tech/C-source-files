// Q5(c) 0/1 knapsack by dynamic programming (relief truck loading).
// Name: ______________   Reg No: ______________
// Build: g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined q5_knapsack.cpp -o q5_knapsack
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Consignment { std::string name; int weight; int value; };
struct LoadPlan { long long bestValue = 0; int totalWeight = 0; std::vector<int> chosen; };  // indices, input order

// dp[i][w] = best value using only the first i consignments with capacity w.
//   dp[0][w] = 0 and dp[i][0] = 0 (unless zero-weight items exist)
//   dp[i][w] = dp[i-1][w]                                   if weight_i > w
//   dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight_i]+value_i) otherwise
// Time O(n*W), space O(n*W) (full table kept so the chosen list can be recovered).
LoadPlan solveKnapsack(const std::vector<Consignment>& items, int capacity,
                       std::vector<std::vector<long long>>* tableOut = nullptr) {
    if (capacity < 0) throw std::invalid_argument("capacity must not be negative");
    for (const Consignment& c : items)
        if (c.weight < 0 || c.value < 0) throw std::invalid_argument("weights and values must not be negative: " + c.name);

    const std::size_t n = items.size();
    const std::size_t W = static_cast<std::size_t>(capacity);
    std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(W + 1, 0));

    for (std::size_t i = 1; i <= n; ++i) {
        const std::size_t wi = static_cast<std::size_t>(items[i - 1].weight);
        const long long vi = items[i - 1].value;
        for (std::size_t w = 0; w <= W; ++w) {
            dp[i][w] = dp[i - 1][w];                                   // leave it out
            if (wi <= w) dp[i][w] = std::max(dp[i][w], dp[i - 1][w - wi] + vi);   // or load it
        }
    }

    // Trace back: item i was loaded exactly when it changed the table value.
    LoadPlan plan;
    plan.bestValue = dp[n][W];
    std::size_t w = W;
    for (std::size_t i = n; i >= 1; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            plan.chosen.push_back(static_cast<int>(i - 1));
            w -= static_cast<std::size_t>(items[i - 1].weight);
            plan.totalWeight += items[i - 1].weight;
        }
    }
    std::reverse(plan.chosen.begin(), plan.chosen.end());
    if (tableOut) *tableOut = dp;
    return plan;
}

static void report(const std::string& title, const std::vector<Consignment>& items, int capacity) {
    std::cout << title << " (capacity " << capacity << ")\n";
    LoadPlan p = solveKnapsack(items, capacity);
    std::cout << "  best value = " << p.bestValue << ", weight used = " << p.totalWeight << ", load:";
    if (p.chosen.empty()) std::cout << " (nothing)";
    for (int i : p.chosen) std::cout << " " << items[static_cast<std::size_t>(i)].name;
    std::cout << "\n";
}

int main() {
    bool ok = true;
    auto check = [&](bool c, const char* w) { std::cout << (c ? "[PASS] " : "[FAIL] ") << w << "\n"; ok = ok && c; };

    std::vector<Consignment> items = {{"A", 6, 30}, {"B", 3, 14}, {"C", 4, 16}, {"D", 2, 9}};
    std::vector<std::vector<long long>> table;
    LoadPlan plan = solveKnapsack(items, 10, &table);

    std::cout << "DP table dp[i][w], rows i = 0..4 (after A, B, C, D), columns w = 0..10\n      w:";
    for (int w = 0; w <= 10; ++w) std::cout << std::setw(4) << w;
    std::cout << "\n";
    for (std::size_t i = 0; i < table.size(); ++i) {
        std::cout << "  i=" << i << (i ? items[i - 1].name : std::string(" ")) << "   ";
        for (long long v : table[i]) std::cout << std::setw(4) << v;
        std::cout << "\n";
    }
    report("Paper example", items, 10);
    check(plan.bestValue == 46 && plan.totalWeight == 10 && plan.chosen == std::vector<int>({0, 2}),
          "paper example: A + C, value 46, weight 10");

    // Further tests
    std::vector<Consignment> heavy = {{"Heavy", 12, 100}, {"Small", 5, 10}};
    report("Test: a consignment heavier than the truck", heavy, 10);
    LoadPlan h = solveKnapsack(heavy, 10);
    check(h.bestValue == 10 && h.chosen == std::vector<int>({1}), "heavier-than-truck item is never loaded");

    report("Test: capacity 0", items, 0);
    check(solveKnapsack(items, 0).bestValue == 0 && solveKnapsack(items, 0).chosen.empty(), "capacity 0 -> value 0, nothing loaded");

    report("Test: no consignments", {}, 10);
    check(solveKnapsack({}, 10).bestValue == 0, "empty consignment list -> value 0");

    report("Test: everything fits", items, 20);
    check(solveKnapsack(items, 20).bestValue == 69, "capacity 20 -> all four loaded, value 69");

    bool threw = false;
    try { solveKnapsack(items, -1); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "negative capacity rejected");

    std::cout << (ok ? "ALL TESTS PASSED\n" : "SOME TESTS FAILED\n");
    return ok ? 0 : 1;
}
