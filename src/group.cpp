#include "group.h"
#include <iostream>
#include <iomanip>
using namespace std;

void Group::addMember(const string& name){
    members.push_back(name);
}

void Group::addExpense(const Expense& e){
    expenses.push_back(e);
}

bool Group::isMember(const string& name) const{
    for(const auto& m:members){
        if(m==name) return true;
    }
    return false;
}

const vector<string>& Group::getMembers() const{
    return members;
}

map<string, int> Group::computeBalances() const{
    map<string, int> balance;

    //initialze balances to 0
    for(const auto& m:members){
        balance[m]=0;
    }

    //iterate through expenses and compute balances
    for(const auto& e:expenses){
        balance[e.paidBy]+=e.amount;
        for(const auto& m:members)
            balance[m]-=e.shareOf(m);
        balance[e.paidBy]-=e.remainderAmount();
    }

    return balance;
}

void Group::printSummary() const{
    int total=0;
    for(const auto& e:expenses){
        cout<<"  "<<left<<setw(15)<<e.description<<setw(15)<<e.paidBy<<"Rs. "<<setw(6)<<e.amount;

        if(e.splitType== SplitType::CUSTOM){
            cout<<"  [ ";
            bool first=true;
            for(const auto& entry:e.customAmounts){
                if(!first) cout<<", ";
                cout<<entry.first<<"="<<entry.second;
                first=false;
            }
            cout<<" ]";
        }

        else {
            cout << "  [ ";

            for (size_t i = 0; i < e.splitAmong.size(); i++) {
                cout << e.splitAmong[i];

                if (i != e.splitAmong.size() - 1)
                    cout << ", ";
            }

            cout << " | Rs."
                 << e.amount /(int)e.splitAmong.size()
                 << " each ]";
        }

        cout << '\n';
        total += e.amount;
    }
    cout << "\n  Total expenses: Rs. " << total << '\n';
}