#pragma once
#include <string>
#include <vector>
#include <map>

enum class SplitType{
    EQUAL,
    SELECT,
    CUSTOM
};

struct Expense {
    std::string description;
    std::string paidBy;
    int amount;
    SplitType splitType;
    std::vector<std::string> splitAmong;
    std::map<std::string, int> customAmounts;

    //constructors
    //equal split or select members
    Expense(std::string desc, std::string paidBy, int amount, SplitType splitType, std::vector<std::string> members)
        :description(desc), paidBy(paidBy), amount(amount), splitType(splitType), splitAmong(members) {}

    //custom split
    Expense(std::string desc, std::string paidBy, int amount, std::map<std::string, int> customAmounts)
        :description(desc), paidBy(paidBy), amount(amount), splitType(SplitType::CUSTOM), customAmounts(customAmounts) {}

    //gives share of any one member for this transaction
    int shareOf(const std::string& person) const{
        if (splitType==SplitType::CUSTOM){
            auto it=customAmounts.find(person);
            return (it!=customAmounts.end()) ? it->second: 0;
        }

        for(const auto& p : splitAmong){
            if (p==person) return amount/splitAmong.size();
        }
        return 0;
    }

    //saves remainder after splitting
    int remainderAmount() const{
        if(splitType==SplitType::CUSTOM) return 0;
        return amount%splitAmong.size();
    }
};