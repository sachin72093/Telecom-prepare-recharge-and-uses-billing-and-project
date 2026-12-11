#include <iostream>
#include <memory>
#include <vector>
#include <limits>
#include <ctime>
#include "Subscriber.h"
#include "Statement.h"
using namespace std;

static const vector<RechargePlan> PLANS = {
    {"Plan-99",   99,  80,  500,  14},
    {"Plan-199", 199, 150, 1500,  28},
    {"Plan-399", 399, 300, 3000,  56}
};

static string currentMonth() {
    time_t t = time(nullptr); char b[8];
    strftime(b, sizeof(b), "%Y-%m", localtime(&t));
    return b;
}

static Subscriber* findSub(vector<unique_ptr<Subscriber>>& subs, const string& ph) {
    for (auto& s : subs) if (s->phone() == ph) return s.get();
    return nullptr;
}

int main() {
    vector<unique_ptr<Subscriber>> subs;
    int ch;
    do {
        cout << "\n=== TELECOM PREPAID BILLING ===\n"
             << "1. Add subscriber\n2. Recharge (+=)\n3. Make call (-=)\n"
             << "4. Use data (-=)\n5. Account summary (<<)\n6. Monthly statement (file read)\n"
             << "7. Advance days (simulate)\n8. Active subscribers\n0. Exit\nChoice: ";
        if (!(cin >> ch)) break;

        try {
            string ph, name;
            if (ch == 1) {
                cout << "Mobile: "; cin >> ph;
                cout << "Name: ";   cin.ignore(); getline(cin, name);
                if (findSub(subs, ph)) { cout << "Already exists.\n"; continue; }
                subs.push_back(make_unique<Subscriber>(ph, name));
                cout << "Subscriber added. Please recharge to activate.\n";
            } else if (ch >= 2 && ch <= 7) {
                cout << "Mobile: "; cin >> ph;
                Subscriber* s = findSub(subs, ph);
                if (!s) { cout << "Subscriber not found.\n"; continue; }

                if (ch == 2) {
                    for (size_t i = 0; i < PLANS.size(); ++i)
                        cout << i + 1 << ". " << PLANS[i].name << " Rs" << PLANS[i].price
                             << " | Talktime Rs" << PLANS[i].talktime << " | "
                             << PLANS[i].dataMB << "MB | " << PLANS[i].validity << " days\n";
                    int p; cout << "Select plan: "; cin >> p;
                    if (p < 1 || p > (int)PLANS.size()) { cout << "Invalid plan.\n"; continue; }
                    *s += PLANS[p - 1];
                    cout << "Recharge successful.\n";
                } else if (ch == 3) {
                    double m; cout << "Call minutes: "; cin >> m;
                    *s -= Usage{Usage::CALL, m};
                    cout << "Call charged.\n";
                } else if (ch == 4) {
                    double mb; cout << "Data used (MB): "; cin >> mb;
                    *s -= Usage{Usage::DATA, mb};
                    cout << "Data deducted.\n";
                } else if (ch == 5) {
                    cout << *s;
                } else if (ch == 6) {
                    string m; cout << "Month (YYYY-MM, 0 = current): "; cin >> m;
                    if (m == "0") m = currentMonth();
                    printMonthlyStatement(ph, m);
                } else if (ch == 7) {
                    int d; cout << "Days to advance: "; cin >> d;
                    s->advanceDays(d);
                    cout << "Done.\n";
                }
            } else if (ch == 8) {
                cout << "Active subscribers: " << Subscriber::activeSubscribers() << "\n";
            }
        } catch (const ExpiredPlanException& e) {
            cout << "[EXPIRED] " << e.what() << "\n";
        } catch (const EmptyBalanceException& e) {
            cout << "[BALANCE] " << e.what() << "\n";
        } catch (const TelecomException& e) {
            cout << "[ERROR] " << e.what() << "\n";
        }
    } while (ch != 0);

    cout << "Goodbye!\n";
    return 0;
}
