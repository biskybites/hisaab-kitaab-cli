#include <iostream>
#include <sstream>
#include <iomanip>
#include "group.h"
#include "settler.h"
#include <string>
#include <vector>
#include <map>

using namespace std;

void printDivider(){
    cout<<string(60,'=')<<"\n";
}

void printHeader(const string& header){
    printDivider();
    cout<<"  "<<header<<"\n";
    printDivider();
}

vector<string> seperate(const string& s){
    vector<string> result;
    stringstream ss(s);
    string word;
    while (getline(ss, word, ',')){
        size_t start = word.find_first_not_of(' ');
        size_t end = word.find_last_not_of(' ');
        if(start==string::npos) continue;
        result.push_back(word.substr(start, end-start+1));
    }
    return result;
}

int main(){
    cout<<"\n";
    printHeader("                 HISAAB KITAAB");
    cout<<"\n";

    //INPUT
    Group group;
    cout<<"Enter groups members (comma seperated):\n";
    string memberInput;
    getline(cin, memberInput);
    for(const auto& m:seperate(memberInput)){
        group.addMember(m);
    }
    cout<<"\n";

    printDivider();
    cout<<"          Add expenses (type 'done' to finish): \n";
    printDivider();

    int expNum=1;
    while(true){
        cout<<"\nExpense No. "<<expNum<<":\n";

        cout<<"  Description:  ";
        string desc;
        getline(cin, desc);
        if(desc=="done") break;

        cout << "  Paid by: ";
        string paidBy;
        getline(cin, paidBy);
        if (!group.isMember(paidBy)) {
            cout << "  [!] " << paidBy << " is not in the group.\n";
            continue;
        }

        cout << "  Amount (Rs): ";
        int amount;
        cin >> amount;
        cin.ignore();

        cout << "  Split type:\n";
        cout << "    1 = Equal among all members\n";
        cout << "    2 = Equal among selected members\n";
        cout << "    3 = Custom amounts per person\n";
        cout << "  Choice: ";
        int splitChoice;
        cin >> splitChoice;
        cin.ignore();

        if (splitChoice == 1) {
            group.addExpense(Expense(desc, paidBy, amount, SplitType::EQUAL,
                             group.getMembers()));
            cout << "  Added. Split equally among "<< group.getMembers().size() << " members.\n";

        } else if (splitChoice == 2) {
            cout << "  Select members (comma separated): ";
            string selectLine;
            getline(cin, selectLine);
            vector<string> selected = seperate(selectLine);

            bool valid = true;
            for (const auto& s : selected) {
                if (!group.isMember(s)) {
                    cout << "  [!] " << s << " is not in the group.\n";
                    valid = false;
                }
            }
            if (!valid) continue;
            group.addExpense(Expense(desc, paidBy, amount, SplitType::SELECT, selected));
            cout << "  Added. Split among " << selected.size()
                 << " members.\n";

        } else if (splitChoice == 3) {
            cout << "  Enter each person's share:\n";
            cout << "  (leave blank or enter 0 to exclude a member)\n\n";

            map<string, int> customAmt;
            int totalCheck = 0;

            for (const auto& m : group.getMembers()) {
                cout << "  " << left << setw(12) << m << ": Rs. ";
                int share;
                cin >> share;
                cin.ignore();
                if (share > 0) {
                    customAmt[m] = share;
                    totalCheck += share;
                }
            }

            if (totalCheck != amount) {
                cout << "\n  [!] Custom amounts sum to Rs." << totalCheck << " but expense is Rs." << amount << ".\n"<< "  Amounts must add up exactly.\n";
                continue;
            }
            group.addExpense(Expense(desc, paidBy, amount, customAmt));
            cout << "  Added.\n";

        } else {
            cout << "  [!] Invalid choice. Please enter 1, 2, or 3.\n";
            continue;
        }
        expNum++;
    }

    //OUTPUT
    cout<<"\n";
    printHeader("                  EXPENSE SUMMARY");
    cout<<"\n";
    group.printSummary();

    auto balances=group.computeBalances();
    cout<<"\n";
    printHeader("                    NET BALANCES");
    cout<<"\n";
    for(const auto& [person, bal]: balances){
        string status;
        if(bal>0) status="(is owed)";
        else if(bal<0) status="(owes)";
        else status="(settled)";
    
        cout<<"  "<<left<<setw(14)<<person<<(bal>=0?"+":"-")<<"Rs. "<<setw(6)<<(bal>=0?bal:-bal)<<" "<<status<<"\n";
    }

    Settler settler;
    auto result=settler.minimize(balances);
    cout<<"\n";
    printDivider();
    cout<<"  MINIMUM SETTLEMENTS  ("<<(expNum-1)<<" expenses to "<<result.size()<<" transactions)\n";
    printDivider();
    cout<<"\n";

    if(result.empty()){
        cout<<" No settlements needed\n";
    }
    else{
        for(const auto& t:result){
            cout<<" "<<left<<setw(14)<<t.from<<"pays "<<left<<setw(14)<<t.to<<"Rs. "<<t.amount<<"\n";
        }
    }

    cout<<"\n";
    printDivider();

    return 0;
}