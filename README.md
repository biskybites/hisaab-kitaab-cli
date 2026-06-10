# Hisaab Kitaab

A command-line expense splitting and debt settlement system written in C++.

The program allows users to add group expenses, split them in different ways, compute net balances, and determine the minimum number of transactions required to settle all debts.

The project was built to explore object-oriented design in C++ and the use of greedy algorithms for cash flow minimization.

---

## Example Run

```text
============================================================
                   HISAAB KITAAB
============================================================

Enter group members (comma seperated):
Keshav, Tanishka, Kavya, Manasvi

============================================================
          Add expenses (type 'done' to finish):
============================================================

Expense No. 1:
  Description:  tickets
  Paid by: Tanishka
  Amount (Rs): 3400
  Split type:
    1 = Equal among all members
    2 = Equal among selected members
    3 = Custom amounts per person
  Choice: 1
  Added. Split equally among 4 members.

Expense No. 2:
  Description:  food
  Paid by: Keshav
  Amount (Rs): 430
  Split type:
    1 = Equal among all members
    2 = Equal among selected members
    3 = Custom amounts per person
  Choice: 3
  Enter each person's share:
  (leave blank or enter 0 to exclude a member)

  Keshav      : Rs. 120
  Tanishka    : Rs. 70
  Kavya       : Rs. 120
  Manasvi     : Rs. 120
  Added.

Expense No. 3:
  Description:  locker
  Paid by: Kavya
  Amount (Rs): 300
  Split type:
    1 = Equal among all members
    2 = Equal among selected members
    3 = Custom amounts per person
  Choice: 2
  Select members (comma separated): Manasvi, Keshav
  Added. Split among 2 members.

Expense No. 4:
  Description:  done

============================================================
                    EXPENSE SUMMARY
============================================================

  tickets        Tanishka       Rs. 3400    [ Keshav, Tanishka, Kavya, Manasvi | Rs.850 each ]
  food           Keshav         Rs. 430     [ Kavya=120, Keshav=120, Manasvi=120, Tanishka=70 ]
  locker         Kavya          Rs. 300     [ Manasvi, Keshav | Rs.150 each ]

  Total expenses: Rs. 4130

============================================================
                      NET BALANCES
============================================================

  Kavya         -Rs. 670    (owes)
  Keshav        -Rs. 690    (owes)
  Manasvi       -Rs. 1120   (owes)
  Tanishka      +Rs. 2480   (is owed)

============================================================
  MINIMUM SETTLEMENTS  (3 expenses to 3 transactions)
============================================================

 Manasvi       pays Tanishka      Rs. 1120
 Keshav        pays Tanishka      Rs. 690
 Kavya         pays Tanishka      Rs. 670

============================================================
```

---

## Split Modes Supported

* **Equal**: divide equally among all group members
* **Selective**: divide equally among specific members only
* **Custom**: specify exact amount per person

---

## How to Build

Requires g++ with C++17 support.

```bash
g++ -std=c++17 src/main.cpp src/group.cpp src/settler.cpp -o hisaab-kitaab
```

## How to Run

```bash
.\hisaab-kitaab
```

---

## Algorithm

Multi-party debt settlement is modelled using net balances for each participant.

After all expenses are processed:

* Positive balance → person is owed money
* Negative balance → person owes money

The settlement step uses:

* A max-heap for creditors
* A min-heap for debtors

At each step, the largest creditor is matched with the largest debtor and the maximum possible amount is settled. This continues until all balances become zero.

```text
Time Complexity: O(N log N) (compared to brute force- O(N!))
Space Complexity: O(N)
```

where N is the number of participants with non-zero balances.

---

## Project Structure

```text
hisaab-kitaab/
├── .gitignore
├── README.md
└── src/
    ├── main.cpp
    ├── expense.h
    ├── group.h
    ├── group.cpp
    ├── settler.h
    └── settler.cpp
```

---

## Design Decisions

### Integer division remainder goes to the payer

When Rs.100 is split among 3 people, each person owes Rs.33 and the remaining Rs.1 goes back to the payer.

This ensures that all balances sum to exactly zero, which is required for the settlement algorithm to work correctly.

```
```
