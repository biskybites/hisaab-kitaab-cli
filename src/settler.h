#pragma once
#include <string>
#include <vector>
#include <map>

struct Transaction{
    std::string from;
    std::string to;
    int amount;
};

class Settler{
    public:
        std::vector<Transaction> minimize(const std::map<std::string, int>& balances);
};