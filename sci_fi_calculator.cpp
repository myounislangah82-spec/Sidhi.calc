// sci_fi_calculator.cpp
// Sci-Fi Themed Calculator — single file C++ program
// Compile: g++ -std=c++17 -O2 sci_fi_calculator.cpp -o sci_fi_calc
// Run: ./sci_fi_calc

#include <bits/stdc++.h>
using namespace std;

#ifdef _WIN32
#include <windows.h>
struct AnsiEnabler {
    AnsiEnabler() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD mode = 0;
            if (GetConsoleMode(hOut, &mode)) {
                SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
            }
        }
    }
} _enableAnsi;
#endif

static const string CYAN = "\033[1;36m";
static const string GREEN = "\033[1;32m";
static const string YELLOW = "\033[1;33m";
static const string RED = "\033[1;31m";
static const string MAG = "\033[1;35m";
static const string RESET = "\033[0m";

void banner() {
    cout << CYAN;
    cout << R"(
   ____  _     ___  _ _____  _____  ___   ___ 
  / ___|| |   / _ \| |_   _||_   _|/ _ \ / _ \
  \___ \| |  | | | | | | |    | | | | | | | | |
   ___) | |__| |_| | | | |    | | | |_| | |_| |
  |____/|_____\__\_\_| |_|    |_|  \___/ \___/ 
)";
    cout << RESET << "\n";
    cout << GREEN << "Welcome to the SIFI (Sci-Fi) Quantum Calculator\n" << RESET;
    cout << YELLOW << "Tip: Input numbers like 3.14, commands by number. Use 'm' store/recall memory.\n\n" << RESET;
}

void show_menu() {
    cout << MAG << "=== MAIN MENU ===" << RESET << "\n";
    cout << "1) Basic (+, -, *, /)\n";
    cout << "2) Advanced (pow, sqrt, log)\n";
    cout << "3) Trigonometry (sin, cos, tan) [angles in radians]\n";
    cout << "4) Factorial (integer >=0)\n";
    cout << "5) Memory store/recall (m)\n";
    cout << "6) Show history\n";
    cout << "0) Exit\n";
    cout << "Choose option: ";
}

double to_double(const string &s) {
    try { return stod(s); } catch(...) { return NAN; }
}

long long factorial_int(long long n) {
    if (n < 0) return -1;
    long long res = 1;
    for (long long i = 2; i <= n; ++i) {
        if (res > LLONG_MAX / i) return -1;
        res *= i;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    banner();
    vector<string> history;
    double memory = 0.0;
    bool memory_set = false;

    while (true) {
        show_menu();
        string opt;
        if (!getline(cin, opt)) break;
        if (opt.empty()) continue;

        if (opt == "0") {
            cout << GREEN << "Shutting down quantum core. Farewell, pilot.\n" << RESET;
            break;
        } else if (opt == "1") {
            cout << YELLOW << "Enter expression: a op b  (example: 3.5 * 2)\n" << RESET;
            cout << ">> ";
            string line; getline(cin, line);
            stringstream ss(line);
            string a_s, op, b_s;
            ss >> a_s >> op >> b_s;
            if (a_s == "m") a_s = to_string(memory);
            if (b_s == "m") b_s = to_string(memory);
            double a = to_double(a_s), b = to_double(b_s);
            double result = NAN;
            bool ok = true;
            if (op == "+") result = a + b;
            else if (op == "-") result = a - b;
            else if (op == "*" || op == "x") result = a * b;
            else if (op == "/") {
                if (b == 0) { cout << RED << "Error: Division by zero\n" << RESET; ok = false; }
                else result = a / b;
            } else { cout << RED << "Unknown operator\n" << RESET; ok = false; }
            if (ok && !isnan(result)) {
                cout << GREEN << "Result: " << result << RESET << "\n";
                history.push_back(line + " = " + to_string(result));
            }

        } else if (opt == "2") {
            cout << YELLOW << "Advanced: choose function: 1) pow 2) sqrt 3) ln 4) log10\n" << RESET;
            cout << "Choice: ";
            string c; getline(cin,c);
            if (c == "1") {
                cout << "Enter base and exponent: ";
                string l; getline(cin,l);
                stringstream ss(l); string bs, es; ss >> bs >> es;
                if (bs=="m") bs=to_string(memory); if (es=="m") es=to_string(memory);
                double base = to_double(bs), exp = to_double(es);
                double r = pow(base, exp);
                cout << GREEN << "pow = " << r << RESET << "\n";
                history.push_back("pow(" + bs + "," + es + ") = " + to_string(r));
            } else if (c == "2") {
                cout << "Enter value: ";
                string s; getline(cin,s); if (s=="m") s=to_string(memory);
                double v = to_double(s);
                if (v < 0) cout << RED << "sqrt of negative number -> nan\n" << RESET;
                else {
                    double r = sqrt(v);
                    cout << GREEN << "sqrt = " << r << RESET << "\n";
                    history.push_back("sqrt(" + s + ") = " + to_string(r));
                }
            } else if (c == "3") {
                cout << "Enter value (>0): ";
                string s; getline(cin,s); if (s=="m") s=to_string(memory);
                double v = to_double(s);
                if (v <= 0) cout << RED << "ln domain error\n" << RESET;
                else { double r = log(v); cout << GREEN << "ln = " << r << RESET << "\n"; history.push_back("ln(" + s + ") = " + to_string(r)); }
            } else if (c == "4") {
                cout << "Enter value (>0): ";
                string s; getline(cin,s); if (s=="m") s=to_string(memory);
                double v = to_double(s);
                if (v <= 0) cout << RED << "log10 domain error\n" << RESET;
                else { double r = log10(v); cout << GREEN << "log10 = " << r << RESET << "\n"; history.push_back("log10(" + s + ") = " + to_string(r)); }
            } else cout << RED << "Unknown choice\n" << RESET;

        } else if (opt == "3") {
            cout << YELLOW << "Trigonometry (angles in radians). Choose: sin cos tan\n" << RESET;
            cout << "Function: ";
            string fn; getline(cin, fn);
            cout << "Enter value (or 'm' for memory): ";
            string s; getline(cin,s); if (s=="m") s=to_string(memory);
            double v = to_double(s);
            double r = NAN;
            if (fn == "sin") r = sin(v);
            else if (fn == "cos") r = cos(v);
            else if (fn == "tan") r = tan(v);
            else { cout << RED << "Unknown trig function\n" << RESET; continue; }
            cout << GREEN << fn << "(" << s << ") = " << r << RESET << "\n";
            history.push_back(fn + "(" + s + ") = " + to_string(r));

        } else if (opt == "4") {
            cout << YELLOW << "Factorial: enter non-negative integer (or 'm')\n" << RESET;
            cout << ">> ";
            string s; getline(cin,s);
            if (s=="m") s = to_string((long long)memory);
            try {
                long long n = stoll(s);
                if (n < 0) { cout << RED << "Factorial of negative not defined\n" << RESET; }
                else {
                    long long f = factorial_int(n);
                    if (f < 0) cout << RED << "Overflow or too large\n" << RESET;
                    else {
                        cout << GREEN << n << "! = " << f << RESET << "\n";
                        history.push_back(s + "! = " + to_string(f));
                    }
                }
            } catch(...) {
                cout << RED << "Invalid integer\n" << RESET;
            }

        } else if (opt == "5" || opt == "m" || opt == "M") {
            cout << YELLOW << "Memory commands: s) store value, r) recall, c) clear\n" << RESET;
            cout << "Choice: ";
            string c; getline(cin,c);
            if (c == "s") {
                cout << "Enter value to store (or 'ans' to store last history result): ";
                string v; getline(cin,v);
                if (v == "ans" && !history.empty()) {
                    string last = history.back();
                    auto pos = last.find('=');
                    if (pos != string::npos) {
                        string val = last.substr(pos+1);
                        memory = to_double(val);
                        memory_set = true;
                        cout << GREEN << "Stored " << memory << " in memory.\n" << RESET;
                    } else cout << RED << "Cannot parse last result\n" << RESET;
                } else {
                    if (v == "m") v = to_string(memory);
                    double d = to_double(v);
                    if (isnan(d)) cout << RED << "Invalid number\n" << RESET;
                    else { memory = d; memory_set = true; cout << GREEN << "Stored " << memory << " in memory.\n" << RESET; }
                }
            } else if (c == "r") {
                if (memory_set) cout << GREEN << "Memory = " << memory << RESET << "\n";
                else cout << YELLOW << "Memory not set\n" << RESET;
            } else if (c == "c") {
                memory = 0; memory_set = false; cout << YELLOW << "Memory cleared\n" << RESET;
            } else cout << RED << "Unknown memory command\n" << RESET;

        } else if (opt == "6") {
            cout << MAG << "== HISTORY (last " << history.size() << " items) ==\n" << RESET;
            if (history.empty()) cout << "(empty)\n";
            else {
                size_t i = 1;
                for (auto &h : history) {
                    cout << i++ << ") " << h << "\n";
                }
            }
            cout << "\n";

        } else {
            string line = opt;
            stringstream ss(line);
            double a; string op; double b;
            if (ss >> a >> op >> b) {
                double r = NAN;
                bool ok = true;
                if (op == "+") r = a + b;
                else if (op == "-") r = a - b;
                else if (op == "*") r = a * b;
                else if (op == "/") {
                    if (b == 0) { cout << RED << "Div by zero\n" << RESET; ok = false; }
                    else r = a / b;
                } else ok = false;
                if (ok) {
                    cout << GREEN << "Result: " << r << RESET << "\n";
                    history.push_back(line + " = " + to_string(r));
                } else cout << RED << "Unknown input. Use menu.\n" << RESET;
            } else {
                cout << RED << "Unknown command. Use menu numbers.\n" << RESET;
            }
        }

        cout << "\n";
    }

    return 0;
}
