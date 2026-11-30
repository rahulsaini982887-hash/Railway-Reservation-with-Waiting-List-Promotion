#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <stdexcept>
using namespace std;

const int MAX = 10;        // size of each array
const int WL_LIMIT = 3;    // max waiting tickets per class

// ---------- Passenger ----------
class Passenger {
public:
    string name;
    int age;
    Passenger() : name(""), age(0) {}
    Passenger(string n, int a) : name(n), age(a) {
        if (a < 1 || a > 120) throw invalid_argument("Invalid age: " + to_string(a));
    }
};

// ---------- Ticket (static counter gives unique PNR) ----------
class Ticket {
    static int counter;
public:
    int pnr;
    Passenger p;
    string cls, status;
    Ticket() : pnr(0) {}
    Ticket(Passenger pass, string c, string s) : pnr(++counter), p(pass), cls(c), status(s) {}
};
int Ticket::counter = 1000;   // first PNR will be 1001

// ---------- Coach (one class: SL / 3A / 2A) ----------
class Coach {
    string cls;
    int seats;
    Ticket confirmed[MAX], waiting[MAX];   // arrays of objects
    int nc = 0, nw = 0;                    // how many in each array
public:
    Coach(string c = "", int s = 0) : cls(c), seats(s) {}
    string name() const { return cls; }

    Ticket book(Passenger p) {
        if (nc < seats) {
            confirmed[nc++] = Ticket(p, cls, "CNF");
            return confirmed[nc - 1];
        }
        if (nw < WL_LIMIT) {
            waiting[nw++] = Ticket(p, cls, "WL");
            return waiting[nw - 1];
        }
        throw runtime_error("Over-booking: " + cls + " seats and waiting list are full");
    }

    // returns true if PNR found; 'promoted' = PNR moved from waiting list (0 if none)
    bool cancel(int pnr, int &promoted) {
        promoted = 0;
        for (int i = 0; i < nc; i++)
            if (confirmed[i].pnr == pnr) {
                for (int j = i; j < nc - 1; j++) confirmed[j] = confirmed[j + 1];
                nc--;
                if (nw > 0) {                          // promote first waiting passenger
                    waiting[0].status = "CNF";
                    confirmed[nc++] = waiting[0];
                    promoted = waiting[0].pnr;
                    for (int j = 0; j < nw - 1; j++) waiting[j] = waiting[j + 1];
                    nw--;
                }
                return true;
            }
        for (int i = 0; i < nw; i++)
            if (waiting[i].pnr == pnr) {
                for (int j = i; j < nw - 1; j++) waiting[j] = waiting[j + 1];
                nw--;
                return true;
            }
        return false;
    }

    void print(ostream &out) const {
        out << "\nClass " << cls << "  (Seats " << seats << ", Confirmed " << nc << ", Waiting " << nw << ")\n";
        for (int i = 0; i < nc; i++)
            out << "  PNR " << confirmed[i].pnr << "  " << confirmed[i].p.name
                << " (" << confirmed[i].p.age << ")  CNF\n";
        for (int i = 0; i < nw; i++)
            out << "  PNR " << waiting[i].pnr << "  " << waiting[i].p.name
                << " (" << waiting[i].p.age << ")  WL/" << i + 1 << "\n";
    }
};

// ---------- Train ----------
class Train {
    string name;
    Coach coaches[3];

    void log(const string &msg) {              // every transaction goes to file
        ofstream f("transactions.txt", ios::app);
        f << msg << "\n";
    }
    Coach &getCoach(const string &cls) {
        for (auto &c : coaches)
            if (c.name() == cls) return c;
        throw invalid_argument("Invalid class: " + cls + " (use SL, 3A or 2A)");
    }
public:
    Train(string n) : name(n) {
        coaches[0] = Coach("SL", 4);
        coaches[1] = Coach("3A", 3);
        coaches[2] = Coach("2A", 2);
    }

    void book(string cls, string pname, int age) {
        try {
            Coach &c = getCoach(cls);
            Passenger p(pname, age);
            Ticket t = c.book(p);
            cout << "Booked: PNR " << t.pnr << " " << pname << " [" << t.status << "]\n";
            log("BOOK   PNR " + to_string(t.pnr) + " " + pname + " age " + to_string(age) + " " + cls + " " + t.status);
        } catch (exception &e) {
            log(string("FAILED BOOK: ") + e.what());
            throw;                              // show the error in main too
        }
    }

    void cancel(int pnr) {
        int promoted;
        for (auto &c : coaches)
            if (c.cancel(pnr, promoted)) {
                cout << "PNR " << pnr << " cancelled.\n";
                log("CANCEL PNR " + to_string(pnr));
                if (promoted) {
                    cout << "Waiting PNR " << promoted << " promoted to CONFIRMED.\n";
                    log("PROMOTE PNR " + to_string(promoted) + " WL -> CNF");
                }
                return;
            }
        log("FAILED CANCEL: PNR " + to_string(pnr) + " not found");
        throw runtime_error("PNR " + to_string(pnr) + " not found");
    }

    void chart(ostream &out) const {
        out << "\n===== RESERVATION CHART : " << name << " =====";
        for (auto &c : coaches) c.print(out);
    }
};

// ---------- Main menu ----------
int main() {
    Train train("Rajdhani Express");
    int choice;
    do {
        cout << "\n1. Book  2. Cancel  3. Chart  0. Exit\nChoice: ";
        cin >> choice;
        try {
            if (choice == 1) {
                string cls, name;
                int n, age;
                cout << "Class (SL/3A/2A): ";  cin >> cls;
                transform(cls.begin(), cls.end(), cls.begin(), ::toupper);
                cout << "Number of passengers: "; cin >> n;
                for (int i = 1; i <= n; i++) {
                    cout << "Passenger " << i << " name: "; getline(cin >> ws, name);
                    cout << "Age: "; cin >> age;
                    try { train.book(cls, name, age); }
                    catch (exception &e) { cout << "Error: " << e.what() << "\n"; }
                }
            } else if (choice == 2) {
                int pnr;
                cout << "PNR to cancel: "; cin >> pnr;
                train.cancel(pnr);
            } else if (choice == 3) { 
                train.chart(cout);
            }
        } catch (exception &e) {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
    return 0;
}