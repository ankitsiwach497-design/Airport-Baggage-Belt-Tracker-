// AIRPORT BAGGAGE BELT TRACKER (short version)
// Concepts: Classes + Function Overloading
// Compile: g++ -std=c++17 -o bt baggage_tracker_short.cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

const string STATUS[] = {"Checked-in", "On belt", "Collected"};

// ---- Class 1: one piece of baggage ----
class Baggage {
public:
    int tag;
    string owner, flight;
    double weight;
    bool fragile;
    int status = 0;     // 0 checked-in, 1 on belt, 2 collected
    int belt = 0;       // 0 = not on a belt

    Baggage(int t, string o, string f, double w, bool fr)
        : tag(t), owner(o), flight(f), weight(w), fragile(fr) {}

    void print() const {
        cout << tag << "  " << setw(8) << left << owner << setw(7) << flight
             << setw(6) << weight << (fragile ? "Fragile " : "Normal  ")
             << setw(11) << STATUS[status] << "Belt " << belt << "\n";
    }
};

// ---- Class 2: a flight and the belt it uses ----
class Flight {
public:
    string no;
    int belt;
    bool international;
};

// ---- Class 3: a conveyor belt with limited capacity ----
class Belt {
public:
    int number, capacity, count = 0;
    bool full() const { return count >= capacity; }
};

// ---- Class 4: the tracker that manages everything ----
class BaggageTracker {
    vector<Baggage> bags;
    vector<Flight> flights;
    vector<Belt> belts;
    int nextTag = 1001;

    Baggage* getBag(int tag) {
        for (auto& b : bags) if (b.tag == tag) return &b;
        return nullptr;
    }

public:
    BaggageTracker() {
        for (int i = 1; i <= 3; i++) belts.push_back({i, 3});            // 3 belts, 3 bags each
        flights = {{"AI101", 1, false}, {"EK502", 2, true}};              // flight -> belt
    }

    int checkIn(string owner, string flight, double kg, bool fragile) {
        bags.emplace_back(nextTag, owner, flight, kg, fragile);
        return nextTag++;
    }

    // ===== OVERLOADING 1: loadOnBelt (3 input forms) =====
    bool loadOnBelt(int tag, int beltNo) {                  // bag + chosen belt
        Baggage* b = getBag(tag);
        if (!b || b->status != 0 || beltNo < 1 || beltNo > 3) return false;
        Belt& belt = belts[beltNo - 1];
        if (belt.full()) return false;
        belt.count++;
        b->belt = beltNo;
        b->status = 1;
        return true;
    }
    bool loadOnBelt(int tag) {                              // bag only -> flight's belt
        Baggage* b = getBag(tag);
        if (!b) return false;
        for (auto& f : flights)
            if (f.no == b->flight) return loadOnBelt(tag, f.belt);
        return false;
    }
    int loadOnBelt(const string& flightNo) {                // whole flight
        int n = 0;
        for (auto& b : bags)
            if (b.flight == flightNo && loadOnBelt(b.tag)) n++;
        return n;
    }

    // ===== OVERLOADING 2: find (3 input forms) =====
    void find(int tag) {                                    // by tag
        if (Baggage* b = getBag(tag)) b->print(); else cout << "Not found\n";
    }
    void find(const string& owner) {                        // by passenger name
        for (auto& b : bags) if (b.owner == owner) b.print();
    }
    void find(const string& flight, int beltNo) {           // by flight + belt
        for (auto& b : bags) if (b.flight == flight && b.belt == beltNo) b.print();
    }

    // ===== OVERLOADING 3: fee (20 kg free, Rs 8 per extra kg) =====
    double fee(double kg) { return kg > 20 ? (kg - 20) * 8 : 0; }
    double fee(double kg, bool fragile) { return fee(kg) + (fragile ? 10 : 0); }
    double fee(double kg, bool fragile, bool intl) {
        double f = fee(kg, fragile);
        return intl ? f * 1.5 : f;
    }

    bool collect(int tag) {
        Baggage* b = getBag(tag);
        if (!b || b->status != 1) return false;
        belts[b->belt - 1].count--;
        b->status = 2;
        b->belt = 0;
        return true;
    }

    void showAll() { for (auto& b : bags) b.print(); }
    void showBelts() {
        for (auto& b : belts)
            cout << "Belt " << b.number << ": " << b.count << "/" << b.capacity << "\n";
    }
};

int main() {
    BaggageTracker t;
    t.checkIn("Rahul", "AI101", 18, false);     // demo data
    t.checkIn("Priya", "AI101", 25, true);
    t.checkIn("Amit", "EK502", 30, false);

    int ch, tag;
    string s;
    do {
        cout << "\n1.Check-in  2.Load bag  3.Find bag  4.Collect  5.Fee  6.All bags  7.Belts  0.Exit\n> ";
        cin >> ch;
        if (ch == 1) {
            string o, f; double w; bool fr;
            cout << "Name Flight Weight Fragile(1/0): ";
            cin >> o >> f >> w >> fr;
            cout << "Tag = " << t.checkIn(o, f, w, fr) << "\n";
        } else if (ch == 2) {
            int m;
            cout << "1.Tag only  2.Tag+Belt  3.Whole flight: "; cin >> m;
            if (m == 1)      { cout << "Tag: "; cin >> tag; cout << (t.loadOnBelt(tag) ? "Loaded\n" : "Failed\n"); }
            else if (m == 2) { int b; cout << "Tag Belt: "; cin >> tag >> b; cout << (t.loadOnBelt(tag, b) ? "Loaded\n" : "Failed\n"); }
            else             { cout << "Flight: "; cin >> s; cout << t.loadOnBelt(s) << " bags loaded\n"; }
        } else if (ch == 3) {
            int m;
            cout << "1.By tag  2.By name  3.By flight+belt: "; cin >> m;
            if (m == 1)      { cout << "Tag: "; cin >> tag; t.find(tag); }
            else if (m == 2) { cout << "Name: "; cin >> s; t.find(s); }
            else             { int b; cout << "Flight Belt: "; cin >> s >> b; t.find(s, b); }
        } else if (ch == 4) {
            cout << "Tag: "; cin >> tag;
            cout << (t.collect(tag) ? "Collected\n" : "Not on belt\n");
        } else if (ch == 5) {
            double w; bool fr, in;
            cout << "Weight Fragile(1/0) International(1/0): "; cin >> w >> fr >> in;
            cout << "Basic: " << t.fee(w) << "  +Fragile: " << t.fee(w, fr)
                 << "  +Intl: " << t.fee(w, fr, in) << "\n";
        } else if (ch == 6) t.showAll();
        else if (ch == 7) t.showBelts();
    } while (ch != 0);
}
