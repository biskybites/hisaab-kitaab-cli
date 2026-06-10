#pragma once
#include <string>
#include <vector>
#include <map>

#include "expense.h"

class Group{
    private:
        std::vector<std::string> members;
        std::vector<Expense> expenses;

    public:
        void addMember(const std::string& name);
        void addExpense(const Expense& e);
        std::map<std::string, int> computeBalances() const;
        void printSummary() const;
        bool isMember(const std::string& name) const;
        const std::vector<std::string>& getMembers() const;
};