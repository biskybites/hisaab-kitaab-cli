#include "settler.h"
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

vector<Transaction> Settler::minimize(const map<string, int>& balances){
    priority_queue<pair<int, string>> credit;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> debt;

    for(const auto& [person, bal]: balances){
        if(bal>0) credit.push({bal, person});
        else if(bal<0) debt.push({bal, person});
    }

    vector<Transaction> answer; //stores final result

    while(credit.empty()==false && debt.empty()==false){
        auto [creditAmount, creditor] = credit.top();
        credit.pop();

        auto [debtAmount, debtor] = debt.top();
        debt.pop();

        int settledAmount=min(creditAmount, -debtAmount);
        answer.push_back({debtor, creditor, settledAmount});
        if(creditAmount-settledAmount >0) credit.push({creditAmount-settledAmount, creditor});
        if(debtAmount+settledAmount <0) debt.push({debtAmount+settledAmount, debtor});
    }

    return answer;
}