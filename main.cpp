#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <string>
#include <limits>
using namespace std;

class Transaction {
public:
    int id;
    string type, category, description;
    double amount;

    Transaction(int i, string t, string c,
                string d, double a) {
        id = i;
        type = t;
        category = c;
        description = d;
        amount = a;
    }
};

class FinTrack {
private:
    vector<Transaction> transactions;
    double monthlyBudget = 0;
    int nextID = 1;

    void clearInput() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    double totalIncome() {
        double total = 0;
        for (auto &t : transactions)
            if (t.type == "Income")
                total += t.amount;
        return total;
    }

    double totalExpense() {
        double total = 0;
        for (auto &t : transactions)
            if (t.type == "Expense")
                total += t.amount;
        return total;
    }

    void saveData() {
        ofstream file("fintrack_data.txt");

        if (!file) {
            cout << "Error saving data!\n";
            return;
        }

        file << monthlyBudget << '\n';
        file << nextID << '\n';

        for (auto &t : transactions) {
            file << t.id << '\n'
                 << t.type << '\n'
                 << t.category << '\n'
                 << t.description << '\n'
                 << t.amount << '\n';
        }
    }

    void loadData() {
        ifstream file("fintrack_data.txt");

        if (!file) return;

        file >> monthlyBudget;
        file >> nextID;

        Transaction* unused = nullptr;
        (void)unused;

        while (true) {
            int id;
            string type, category, description;
            double amount;

            if (!(file >> id)) break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, type) ||
                !getline(file, category) ||
                !getline(file, description) ||
                !(file >> amount)) {
                transactions.clear();
                nextID = 1;
                break;
            }

            transactions.emplace_back(
                id, type, category, description, amount
            );
        }
    }

    void heading(string title) {
        cout << "\n========================================\n";
        cout << "       " << title << "\n";
        cout << "========================================\n";
    }

public:
    FinTrack() {
        loadData();
    }

    void addTransaction(string type) {
        heading("ADD " + type);

        string category, description;
        double amount;

        cout << "Enter category: ";
        getline(cin, category);

        cout << "Enter description: ";
        getline(cin, description);

        cout << "Enter amount: Rs. ";
        if (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount!\n";
            cin.clear();
            clearInput();
            return;
        }
        clearInput();

        transactions.emplace_back(
            nextID++, type, category, description, amount
        );

        saveData();

        cout << "\nTransaction added successfully!\n";
    }

    void showTransactions() {
        heading("TRANSACTION HISTORY");

        if (transactions.empty()) {
            cout << "No transactions found.\n";
            return;
        }

        cout << left << setw(6) << "ID"
             << setw(12) << "TYPE"
             << setw(15) << "CATEGORY"
             << setw(20) << "DESCRIPTION"
             << "AMOUNT\n";

        cout << string(65, '-') << "\n";

        for (auto &t : transactions) {
            cout << left << setw(6) << t.id
                 << setw(12) << t.type
                 << setw(15) << t.category
                 << setw(20) << t.description
                 << fixed << setprecision(2)
                 << "Rs. " << t.amount << "\n";
        }
    }

    void searchCategory() {
        heading("SEARCH TRANSACTIONS");

        string search;
        cout << "Enter category: ";
        getline(cin, search);

        bool found = false;

        for (auto &t : transactions) {
            if (t.category == search) {
                cout << "\nID: " << t.id
                     << "\nType: " << t.type
                     << "\nDescription: " << t.description
                     << "\nAmount: Rs. " << t.amount << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "No matching transactions found.\n";
    }

    void deleteTransaction() {
        heading("DELETE TRANSACTION");

        int id;
        cout << "Enter transaction ID: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            clearInput();
            return;
        }
        clearInput();

        auto it = find_if(
            transactions.begin(), transactions.end(),
            [id](const Transaction &t) {
                return t.id == id;
            }
        );

        if (it != transactions.end()) {
            transactions.erase(it);
            saveData();
            cout << "Transaction deleted successfully!\n";
        } else {
            cout << "Transaction not found!\n";
        }
    }

    void setBudget() {
        heading("SET MONTHLY BUDGET");

        cout << "Enter budget amount: Rs. ";

        if (!(cin >> monthlyBudget) || monthlyBudget <= 0) {
            cout << "Invalid budget!\n";
            cin.clear();
            clearInput();
            return;
        }
        clearInput();

        saveData();
        cout << "Budget updated successfully!\n";
    }

    void dashboard() {
        heading("FINANCIAL DASHBOARD");

        double income = totalIncome();
        double expense = totalExpense();

        cout << fixed << setprecision(2);

        cout << "Total Income   : Rs. " << income << "\n";
        cout << "Total Expenses : Rs. " << expense << "\n";
        cout << "Balance        : Rs. "
             << income - expense << "\n";

        cout << "Monthly Budget : Rs. "
             << monthlyBudget << "\n";

        if (monthlyBudget > 0) {
            cout << "Budget Left    : Rs. "
                 << monthlyBudget - expense << "\n";

            if (expense > monthlyBudget)
                cout << "\nWARNING: Budget exceeded!\n";
            else
                cout << "\nYou are within your budget.\n";
        }

        if (expense > 0) {
            double percentage = 0;

            if (monthlyBudget > 0)
                percentage = expense / monthlyBudget * 100;

            cout << "Budget Used    : "
                 << percentage << "%\n";
        }
    }

    void expenseReport() {
        heading("EXPENSE REPORT");

        double highest = 0;
        string highestCategory = "None";

        for (auto &t : transactions) {
            if (t.type == "Expense" &&
                t.amount > highest) {
                highest = t.amount;
                highestCategory = t.category;
            }
        }

        cout << "Total Expenses: Rs. "
             << totalExpense() << "\n";

        cout << "Highest Expense: Rs. "
             << highest << "\n";

        cout << "Category: " << highestCategory << "\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n";
            cout << "========================================\n";
            cout << "          F I N T R A C K\n";
            cout << "       SMART FINANCE MANAGER\n";
            cout << "========================================\n";

            cout << " 1. Add Income\n";
            cout << " 2. Add Expense\n";
            cout << " 3. View Transactions\n";
            cout << " 4. Search by Category\n";
            cout << " 5. Delete Transaction\n";
            cout << " 6. Set Monthly Budget\n";
            cout << " 7. Financial Dashboard\n";
            cout << " 8. Expense Report\n";
            cout << " 9. Exit\n";

            cout << "----------------------------------------\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Please enter a valid number!\n";
                cin.clear();
                clearInput();
                continue;
            }
            clearInput();

            switch (choice) {
                case 1:
                    addTransaction("Income");
                    break;

                case 2:
                    addTransaction("Expense");
                    break;

                case 3:
                    showTransactions();
                    break;

                case 4:
                    searchCategory();
                    break;

                case 5:
                    deleteTransaction();
                    break;

                case 6:
                    setBudget();
                    break;

                case 7:
                    dashboard();
                    break;

                case 8:
                    expenseReport();
                    break;

                case 9:
                    saveData();
                    cout << "\nThank you for using FinTrack!\n";
                    break;

                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } while (choice != 9);
    }
};

int main() {
    FinTrack app;
    app.menu();

    return 0;
}
