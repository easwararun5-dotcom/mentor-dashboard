/*
 * =====================================================================
 *  STUDENT PERFORMANCE MANAGEMENT SYSTEM
 *  DA2 – OOP Mini Project | C++ with WebAssembly
 * =====================================================================
 *  Concepts: OOP, File Handling (fstream), STL (vector, map, algorithm)
 *  Classes  : User, Student, Manager
 * =====================================================================
 */

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <map>
#include <iomanip>
#include <ctime>
#include <limits>
using namespace std;

// ─── ANSI Color Codes ──────────────────────────────────────────────
#define RESET    "\033[0m"
#define BOLD     "\033[1m"
#define GREEN    "\033[32m"
#define RED      "\033[31m"
#define CYAN     "\033[36m"
#define YELLOW   "\033[33m"
#define MAGENTA  "\033[35m"
#define BLUE     "\033[34m"
#define WHITE    "\033[37m"
#define BG_DARK  "\033[40m"
#define B_GREEN  "\033[1;32m"
#define B_CYAN   "\033[1;36m"
#define B_RED    "\033[1;31m"
#define B_YELLOW "\033[1;33m"

// ─── Utility Functions ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch = '=', int n = 70) {
    cout << CYAN;
    for (int i = 0; i < n; i++) cout << ch;
    cout << RESET << endl;
}

void printTitle(const string& t) {
    printLine('=');
    int pad = (70 - (int)t.length()) / 2;
    cout << CYAN << string(pad, ' ') << BOLD << WHITE << t << RESET << endl;
    printLine('=');
}

void printSubTitle(const string& t) {
    printLine('-', 50);
    cout << YELLOW << "  >> " << t << RESET << endl;
    printLine('-', 50);
}

void pause() {
    cout << "\n" << CYAN << "  Press Enter to continue..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

bool confirmAction(const string& msg) {
    char ch;
    cout << B_YELLOW << "  [?] " << msg << " (y/n): " << RESET;
    cin >> ch;
    cin.ignore();
    return (ch == 'y' || ch == 'Y');
}

int getIntInRange(const string& prompt, int lo, int hi) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= lo && val <= hi) {
            cin.ignore();
            return val;
        }
        cout << B_RED << "  [!] Enter a number between " << lo << " and " << hi << RESET << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ─────────────────────────────────────────────────────────────────
//  CLASS : User
//  Handles login authentication and password management
// ─────────────────────────────────────────────────────────────────
class User {
private:
    string username;
    string password;
    string role;
    int failedAttempts;

    // Simple hash to avoid storing plain-text password in memory
    // (Not cryptographic – just for demonstration)
    string simpleHash(const string& s) {
        unsigned long h = 5381;
        for (char c : s) h = ((h << 5) + h) + c;
        return to_string(h);
    }

public:
    User(const string& u = "admin",
         const string& p = "1234",
         const string& r = "admin")
        : username(u), role(r), failedAttempts(0) {
        password = simpleHash(p);
    }

    bool login(const string& u, const string& p) {
        return (u == username && simpleHash(p) == password);
    }

    string getRole() const { return role; }
    string getUsername() const { return username; }

    bool changePassword() {
        string old, np, confirm;
        cout << "\n  Current password : ";
        cin >> old;
        if (simpleHash(old) != password) {
            cout << B_RED << "  [!] Incorrect current password.\n" << RESET;
            return false;
        }
        cout << "  New password     : ";
        cin >> np;
        cout << "  Confirm password : ";
        cin >> confirm;
        if (np != confirm) {
            cout << B_RED << "  [!] Passwords do not match.\n" << RESET;
            return false;
        }
        if (np.length() < 4) {
            cout << B_RED << "  [!] Password too short (min 4 chars).\n" << RESET;
            return false;
        }
        password = simpleHash(np);
        cout << B_GREEN << "  [✓] Password updated successfully!\n" << RESET;
        cin.ignore();
        return true;
    }
};

// ─────────────────────────────────────────────────────────────────
//  CLASS : Student
//  Stores and computes student academic records
// ─────────────────────────────────────────────────────────────────
class Student {
private:
    int    regNo;
    string name;
    string department;
    int    cat1, cat2, fat;
    int    total;
    float  avg;
    char   grade;
    string remark;

    void computeGrade() {
        total = cat1 + cat2 + fat;
        avg   = total / 3.0f;

        if      (avg >= 90) { grade = 'O'; remark = "Outstanding"; }
        else if (avg >= 80) { grade = 'A'; remark = "Excellent";   }
        else if (avg >= 70) { grade = 'B'; remark = "Good";        }
        else if (avg >= 60) { grade = 'C'; remark = "Average";     }
        else if (avg >= 50) { grade = 'D'; remark = "Below Avg";   }
        else                { grade = 'F'; remark = "Fail";        }
    }

public:
    // Default constructor
    Student() : regNo(0), cat1(0), cat2(0), fat(0),
                total(0), avg(0.0f), grade('F') {}

    // Parameterised constructor
    Student(int r, const string& n, const string& dept,
            int a, int b, int c)
        : regNo(r), name(n), department(dept),
          cat1(a), cat2(b), fat(c) {
        computeGrade();
    }

    // ── Getters ──────────────────────────────────────────────────
    int    getRegNo()     const { return regNo;      }
    string getName()      const { return name;       }
    string getDept()      const { return department; }
    int    getCat1()      const { return cat1;       }
    int    getCat2()      const { return cat2;       }
    int    getFAT()       const { return fat;        }
    int    getTotal()     const { return total;      }
    float  getAvg()       const { return avg;        }
    char   getGrade()     const { return grade;      }
    string getRemark()    const { return remark;     }

    // ── Update marks ─────────────────────────────────────────────
    void updateMarks(int a, int b, int c) {
        cat1 = a; cat2 = b; fat = c;
        computeGrade();
    }

    void updateName(const string& n) { name = n; }
    void updateDept(const string& d) { department = d; }

    // ── Display one row in tabular form ──────────────────────────
    void displayRow() const {
        // Color by grade
        string gradeColor;
        if      (grade == 'O' || grade == 'A') gradeColor = B_GREEN;
        else if (grade == 'B' || grade == 'C') gradeColor = B_YELLOW;
        else if (grade == 'D')                 gradeColor = YELLOW;
        else                                   gradeColor = B_RED;

        cout << CYAN << "│" << RESET
             << setw(8)  << left  << regNo
             << setw(16) << left  << name.substr(0, 15)
             << setw(10) << left  << department.substr(0, 9)
             << setw(6)  << right << cat1
             << setw(6)  << right << cat2
             << setw(6)  << right << fat
             << setw(7)  << right << total
             << setw(7)  << right << fixed << setprecision(1) << avg
             << "   " << gradeColor << grade << RESET
             << "  " << gradeColor << remark << RESET
             << "\n";
    }

    // ── Display full student card ─────────────────────────────────
    void displayCard() const {
        string gradeColor = (grade == 'F') ? B_RED
                          : (grade == 'O' || grade == 'A') ? B_GREEN
                          : B_YELLOW;
        printLine('-', 55);
        cout << CYAN << "  Reg No     : " << RESET << regNo          << "\n";
        cout << CYAN << "  Name       : " << RESET << name           << "\n";
        cout << CYAN << "  Department : " << RESET << department      << "\n";
        cout << CYAN << "  CAT-1      : " << RESET << cat1 << " / 100\n";
        cout << CYAN << "  CAT-2      : " << RESET << cat2 << " / 100\n";
        cout << CYAN << "  FAT        : " << RESET << fat  << " / 100\n";
        printLine('-', 55);
        cout << CYAN << "  Total      : " << RESET << total << " / 300\n";
        cout << CYAN << "  Average    : " << RESET << fixed << setprecision(2) << avg << "\n";
        cout << CYAN << "  Grade      : " << gradeColor << grade << "  (" << remark << ")" << RESET << "\n";
        printLine('-', 55);
    }

    // ── Performance bar ──────────────────────────────────────────
    void displayBar() const {
        int filled = (int)(avg / 5);   // scale 100 → 20 chars
        string barColor = (grade == 'F') ? RED
                        : (avg >= 80) ? GREEN
                        : YELLOW;
        cout << setw(15) << left << name.substr(0, 14) << " │";
        cout << barColor;
        for (int i = 0; i < 20; i++)
            cout << (i < filled ? "█" : "░");
        cout << RESET << "│ " << barColor << fixed << setprecision(1) << avg << "%" << RESET << "\n";
    }

    // ── Serialize / Deserialize ───────────────────────────────────
    string toCSV() const {
        return to_string(regNo) + "," + name + "," + department + ","
             + to_string(cat1)  + "," + to_string(cat2) + ","
             + to_string(fat);
    }

    bool fromCSV(const string& line) {
        stringstream ss(line);
        string tok;
        try {
            getline(ss, tok, ','); regNo      = stoi(tok);
            getline(ss, name, ',');
            getline(ss, department, ',');
            getline(ss, tok, ','); cat1       = stoi(tok);
            getline(ss, tok, ','); cat2       = stoi(tok);
            getline(ss, tok, ','); fat        = stoi(tok);
            computeGrade();
            return true;
        } catch (...) {
            return false;
        }
    }
};

// ─────────────────────────────────────────────────────────────────
//  CLASS : Manager
//  Manages the student collection and all operations
// ─────────────────────────────────────────────────────────────────
class Manager {
private:
    vector<Student> students;
    const string dataFile   = "students.csv";
    const string backupFile = "students_backup.csv";

    bool validateMarks(int a, int b, int c) {
        return (a >= 0 && a <= 100 &&
                b >= 0 && b <= 100 &&
                c >= 0 && c <= 100);
    }

    bool isDuplicate(int regNo) const {
        for (const auto& s : students)
            if (s.getRegNo() == regNo) return true;
        return false;
    }

    int findIndex(int regNo) const {
        for (int i = 0; i < (int)students.size(); i++)
            if (students[i].getRegNo() == regNo) return i;
        return -1;
    }

    void printTableHeader() const {
        printLine('-', 78);
        cout << CYAN << "│" << RESET
             << BOLD
             << setw(8)  << left  << "RegNo"
             << setw(16) << left  << "Name"
             << setw(10) << left  << "Dept"
             << setw(6)  << right << "C1"
             << setw(6)  << right << "C2"
             << setw(6)  << right << "FAT"
             << setw(7)  << right << "Total"
             << setw(7)  << right << "Avg"
             << "   " << "Gr  Remark"
             << RESET << "\n";
        printLine('-', 78);
    }

public:
    // ── Load from file ───────────────────────────────────────────
    void load() {
        ifstream f(dataFile);
        if (!f.is_open()) return;
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            Student s;
            if (s.fromCSV(line))
                students.push_back(s);
        }
        f.close();
    }

    // ── Save to file ─────────────────────────────────────────────
    void save() {
        ofstream f(dataFile);
        for (const auto& s : students)
            f << s.toCSV() << "\n";
        f.close();
    }

    // ── Backup ───────────────────────────────────────────────────
    void backup() {
        ofstream b(backupFile);
        for (const auto& s : students)
            b << s.toCSV() << "\n";
        b.close();
        cout << B_GREEN << "  [✓] Backup created: " << backupFile << RESET << "\n";
    }

    // ── Restore from backup ──────────────────────────────────────
    void restore() {
        ifstream b(backupFile);
        if (!b.is_open()) {
            cout << B_RED << "  [!] No backup file found.\n" << RESET;
            return;
        }
        students.clear();
        string line;
        while (getline(b, line)) {
            if (line.empty()) continue;
            Student s;
            if (s.fromCSV(line))
                students.push_back(s);
        }
        b.close();
        save();
        cout << B_GREEN << "  [✓] Data restored from backup.\n" << RESET;
    }

    // ── Add student ──────────────────────────────────────────────
    void addStudent() {
        printSubTitle("ADD NEW STUDENT");
        int regNo;
        cout << "  Register Number : ";
        cin >> regNo; cin.ignore();

        if (isDuplicate(regNo)) {
            cout << B_RED << "  [!] Register number already exists!\n" << RESET;
            return;
        }

        string name, dept;
        cout << "  Full Name       : ";
        getline(cin, name);
        if (name.empty()) { cout << B_RED << "  [!] Name cannot be empty.\n" << RESET; return; }

        cout << "  Department      : ";
        getline(cin, dept);
        if (dept.empty()) dept = "General";

        int c1 = getIntInRange("  CAT-1 (0-100)  : ", 0, 100);
        int c2 = getIntInRange("  CAT-2 (0-100)  : ", 0, 100);
        int ft = getIntInRange("  FAT   (0-100)  : ", 0, 100);

        students.emplace_back(regNo, name, dept, c1, c2, ft);
        save();

        cout << B_GREEN << "\n  [✓] Student added successfully!\n" << RESET;
        students.back().displayCard();
    }

    // ── Display all students ─────────────────────────────────────
    void displayAll() const {
        if (students.empty()) {
            cout << B_YELLOW << "\n  No students found.\n" << RESET; return;
        }
        printTitle("ALL STUDENTS");
        printTableHeader();
        for (const auto& s : students) s.displayRow();
        printLine('-', 78);
        cout << CYAN << "  Total records: " << RESET << students.size() << "\n";
    }

    // ── Search by name ───────────────────────────────────────────
    void searchByName() const {
        printSubTitle("SEARCH BY NAME");
        string key;
        cout << "  Enter name (partial OK): ";
        getline(cin, key);
        transform(key.begin(), key.end(), key.begin(), ::tolower);

        bool found = false;
        printTableHeader();
        for (const auto& s : students) {
            string n = s.getName();
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(key) != string::npos) {
                s.displayRow(); found = true;
            }
        }
        printLine('-', 78);
        if (!found) cout << B_YELLOW << "  No matches found.\n" << RESET;
    }

    // ── Search by reg no ─────────────────────────────────────────
    void searchByRegNo() const {
        printSubTitle("SEARCH BY REG NO");
        int r;
        cout << "  Enter Reg No: ";
        cin >> r; cin.ignore();

        int idx = findIndex(r);
        if (idx == -1) {
            cout << B_RED << "  [!] Student not found.\n" << RESET; return;
        }
        students[idx].displayCard();
    }

    // ── Edit student ─────────────────────────────────────────────
    void editStudent() {
        printSubTitle("EDIT STUDENT");
        int r;
        cout << "  Enter Reg No to edit: ";
        cin >> r; cin.ignore();

        int idx = findIndex(r);
        if (idx == -1) {
            cout << B_RED << "  [!] Student not found.\n" << RESET; return;
        }

        students[idx].displayCard();
        cout << "\n  What to update?\n";
        cout << "  1. Name\n  2. Department\n  3. Marks\n  4. All\n";
        int ch = getIntInRange("  Choice: ", 1, 4);

        if (ch == 1 || ch == 4) {
            string name;
            cout << "  New Name: ";
            getline(cin, name);
            if (!name.empty()) students[idx].updateName(name);
        }
        if (ch == 2 || ch == 4) {
            string dept;
            cout << "  New Department: ";
            getline(cin, dept);
            if (!dept.empty()) students[idx].updateDept(dept);
        }
        if (ch == 3 || ch == 4) {
            int c1 = getIntInRange("  CAT-1 (0-100): ", 0, 100);
            int c2 = getIntInRange("  CAT-2 (0-100): ", 0, 100);
            int ft = getIntInRange("  FAT   (0-100): ", 0, 100);
            students[idx].updateMarks(c1, c2, ft);
        }
        save();
        cout << B_GREEN << "  [✓] Student updated!\n" << RESET;
        students[idx].displayCard();
    }

    // ── Delete by reg no ─────────────────────────────────────────
    void deleteStudent() {
        printSubTitle("DELETE STUDENT");
        int r;
        cout << "  Enter Reg No to delete: ";
        cin >> r; cin.ignore();

        int idx = findIndex(r);
        if (idx == -1) {
            cout << B_RED << "  [!] Student not found.\n" << RESET; return;
        }
        students[idx].displayCard();
        if (confirmAction("Delete this student?")) {
            students.erase(students.begin() + idx);
            save();
            cout << B_GREEN << "  [✓] Deleted.\n" << RESET;
        } else {
            cout << YELLOW << "  Cancelled.\n" << RESET;
        }
    }

    // ── Delete all ───────────────────────────────────────────────
    void deleteAll() {
        if (students.empty()) { cout << B_YELLOW << "  No records.\n" << RESET; return; }
        if (confirmAction("DELETE ALL students? This cannot be undone")) {
            backup();   // auto-backup before wipe
            students.clear();
            save();
            cout << B_GREEN << "  [✓] All records deleted. Backup saved.\n" << RESET;
        }
    }

    // ── Filter by grade ──────────────────────────────────────────
    void filterByGrade() const {
        printSubTitle("FILTER BY GRADE");
        cout << "  Grades: O A B C D F\n  Enter grade: ";
        char g; cin >> g; cin.ignore();
        g = toupper(g);

        bool found = false;
        printTableHeader();
        for (const auto& s : students) {
            if (s.getGrade() == g) { s.displayRow(); found = true; }
        }
        printLine('-', 78);
        if (!found) cout << B_YELLOW << "  No students with grade " << g << ".\n" << RESET;
    }

    // ── Filter pass / fail ───────────────────────────────────────
    void filterPassFail() const {
        printSubTitle("PASS / FAIL FILTER");
        cout << "  Show: 1. Pass only   2. Fail only   3. Both\n";
        int ch = getIntInRange("  Choice: ", 1, 3);

        printTableHeader();
        for (const auto& s : students) {
            bool fail = (s.getGrade() == 'F');
            if (ch == 1 && !fail) s.displayRow();
            else if (ch == 2 && fail) s.displayRow();
            else if (ch == 3) s.displayRow();
        }
        printLine('-', 78);
    }

    // ── Statistics ───────────────────────────────────────────────
    void statistics() const {
        if (students.empty()) {
            cout << B_YELLOW << "\n  No data to analyse.\n" << RESET; return;
        }
        printTitle("STATISTICS");

        float sumTotal = 0, sumC1 = 0, sumC2 = 0, sumFAT = 0;
        int hi = -1, lo = 301;
        string hiName, loName;

        map<char, int> gradeDist;

        for (const auto& s : students) {
            sumTotal += s.getTotal();
            sumC1    += s.getCat1();
            sumC2    += s.getCat2();
            sumFAT   += s.getFAT();
            gradeDist[s.getGrade()]++;

            if (s.getTotal() > hi) { hi = s.getTotal(); hiName = s.getName(); }
            if (s.getTotal() < lo) { lo = s.getTotal(); loName = s.getName(); }
        }

        int n = (int)students.size();
        cout << "\n";
        cout << CYAN << "  ┌─ Component Averages ───────────────────────────┐\n" << RESET;
        cout << CYAN << "  │" << RESET << "  CAT-1 Average : " << YELLOW << fixed << setprecision(2) << sumC1/n   << RESET << "\n";
        cout << CYAN << "  │" << RESET << "  CAT-2 Average : " << YELLOW << fixed << setprecision(2) << sumC2/n   << RESET << "\n";
        cout << CYAN << "  │" << RESET << "  FAT   Average : " << YELLOW << fixed << setprecision(2) << sumFAT/n  << RESET << "\n";
        cout << CYAN << "  │" << RESET << "  Total Average : " << GREEN  << fixed << setprecision(2) << sumTotal/n<< RESET << "\n";
        cout << CYAN << "  └────────────────────────────────────────────────┘\n\n" << RESET;

        cout << CYAN << "  ┌─ Extremes ──────────────────────────────────────┐\n" << RESET;
        cout << CYAN << "  │" << RESET << "  Highest : " << B_GREEN  << hiName << " (" << hi << ")" << RESET << "\n";
        cout << CYAN << "  │" << RESET << "  Lowest  : " << B_RED    << loName << " (" << lo << ")" << RESET << "\n";
        cout << CYAN << "  └────────────────────────────────────────────────┘\n\n" << RESET;

        cout << CYAN << "  ┌─ Grade Distribution ────────────────────────────┐\n" << RESET;
        for (auto& [g, cnt] : gradeDist) {
            string gc = (g == 'F') ? RED : (g == 'O' || g == 'A') ? GREEN : YELLOW;
            int bar = (cnt * 20) / n;
            cout << CYAN << "  │" << RESET << "  " << gc << g << RESET
                 << "  [";
            cout << gc;
            for (int i = 0; i < 20; i++) cout << (i < bar ? "█" : "░");
            cout << RESET << "] " << YELLOW << cnt << RESET << "\n";
        }
        cout << CYAN << "  └────────────────────────────────────────────────┘\n" << RESET;
    }

    // ── Performance bands with bars ──────────────────────────────
    void performanceBands() const {
        if (students.empty()) { cout << B_YELLOW << "\n  No data.\n" << RESET; return; }
        printTitle("PERFORMANCE CHART");
        cout << "\n";
        for (const auto& s : students) s.displayBar();
        cout << "\n";
        cout << GREEN  << "  ████ " << RESET << "80–100  Excellent\n";
        cout << YELLOW << "  ████ " << RESET << "50–79   Moderate\n";
        cout << RED    << "  ████ " << RESET << "0–49    Needs Improvement\n";
    }

    // ── Rankings ─────────────────────────────────────────────────
    void showRankings() {
        if (students.empty()) { cout << B_YELLOW << "\n  No data.\n" << RESET; return; }
        printTitle("STUDENT RANKINGS");

        // Sort a copy to avoid permanently changing the order
        vector<Student> sorted = students;
        sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
            return a.getTotal() > b.getTotal();
        });

        int rank = 1;
        printTableHeader();
        for (auto& s : sorted) {
            string medal = (rank == 1) ? " 🥇" : (rank == 2) ? " 🥈" : (rank == 3) ? " 🥉" : "";
            cout << CYAN << " " << setw(3) << rank++ << " " << RESET;
            s.displayRow();
            if (rank <= 4) cout << medal << "\n";
        }
        printLine('-', 78);
    }

    // ── Department-wise summary ───────────────────────────────────
    void deptSummary() const {
        if (students.empty()) { cout << B_YELLOW << "\n  No data.\n" << RESET; return; }
        printTitle("DEPARTMENT SUMMARY");

        map<string, vector<float>> deptMap;
        for (const auto& s : students)
            deptMap[s.getDept()].push_back(s.getAvg());

        printLine('-', 50);
        cout << BOLD << setw(16) << left  << "Department"
                     << setw(10) << right << "Students"
                     << setw(12) << right << "Avg Score\n" << RESET;
        printLine('-', 50);

        for (auto& [dept, avgs] : deptMap) {
            float sum = 0;
            for (float a : avgs) sum += a;
            float deptAvg = sum / (float)avgs.size();
            cout << setw(16) << left  << dept
                 << setw(10) << right << avgs.size()
                 << setw(11) << right << fixed << setprecision(2) << deptAvg << "\n";
        }
        printLine('-', 50);
    }

    // ── Dashboard ────────────────────────────────────────────────
    void dashboard() const {
        if (students.empty()) { cout << B_YELLOW << "\n  No data.\n" << RESET; return; }
        printTitle("QUICK DASHBOARD");

        int total = (int)students.size();
        int pass = 0, fail = 0, outstanding = 0;
        float sumAvg = 0;

        for (const auto& s : students) {
            sumAvg += s.getAvg();
            if (s.getGrade() == 'F') fail++;
            else                     pass++;
            if (s.getGrade() == 'O') outstanding++;
        }

        float passRate = (pass * 100.0f) / total;
        float overallAvg = sumAvg / total;

        cout << "\n";
        auto box = [](const string& label, const string& value, const string& color) {
            cout << "  ┌──────────────────────────┐\n";
            cout << "  │  " << color << setw(10) << left << label << RESET << "              │\n";
            cout << "  │  " << color << BOLD << setw(20) << left << value << RESET << "      │\n";
            cout << "  └──────────────────────────┘\n\n";
        };

        box("Total Students",  to_string(total),      CYAN);
        box("Pass Rate",       to_string((int)passRate) + "%", GREEN);
        box("Outstanding",     to_string(outstanding), YELLOW);
        box("Class Average",   to_string((int)overallAvg), MAGENTA);
        box("Failed",          to_string(fail),        RED);
    }

    int size() const { return (int)students.size(); }
};

// ─────────────────────────────────────────────────────────────────
//  MAIN – Entry point
// ─────────────────────────────────────────────────────────────────
int main() {
    // ── Login ───────────────────────────────────────────────────
    User user("admin", "1234", "admin");   // default credentials
    bool loggedIn = false;
    int maxAttempts = 3;

    clearScreen();
    printTitle("STUDENT PERFORMANCE MANAGEMENT SYSTEM");
    cout << "\n" << CYAN << "  Default login: admin / 1234\n\n" << RESET;

    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        string u, p;
        cout << YELLOW << "  Attempt " << attempt << "/" << maxAttempts << "\n" << RESET;
        cout << "  Username : "; cin >> u;
        cout << "  Password : "; cin >> p;
        cin.ignore();

        if (user.login(u, p)) {
            loggedIn = true;
            cout << B_GREEN << "\n  [✓] Login successful! Welcome, " << u << "\n" << RESET;
            break;
        } else {
            cout << B_RED << "  [✗] Invalid credentials.\n\n" << RESET;
        }
    }

    if (!loggedIn) {
        cout << B_RED << "\n  [!] Too many failed attempts. Exiting.\n" << RESET;
        return 1;
    }

    // ── Load data ───────────────────────────────────────────────
    Manager mgr;
    mgr.load();

    // ── Main menu loop ───────────────────────────────────────────
    int choice;
    do {
        clearScreen();
        printTitle("STUDENT PERFORMANCE MANAGEMENT SYSTEM");
        cout << CYAN << "\n  Role: " << RESET << user.getRole()
             << CYAN << "   |   Records: " << RESET << mgr.size() << "\n\n";

        cout << CYAN   << "  ─ RECORDS ──────────────────────────────\n" << RESET;
        cout << WHITE  << "   1. Add Student\n";
        cout << WHITE  << "   2. Display All\n";
        cout << WHITE  << "   3. Search by Name\n";
        cout << WHITE  << "   4. Search by Reg No\n";
        cout << WHITE  << "   5. Edit Student\n";
        cout << WHITE  << "   6. Delete Student\n";

        cout << CYAN   << "\n  ─ ANALYSIS ─────────────────────────────\n" << RESET;
        cout << WHITE  << "   7. Filter by Grade\n";
        cout << WHITE  << "   8. Pass / Fail Filter\n";
        cout << WHITE  << "   9. Statistics\n";
        cout << WHITE  << "  10. Performance Chart\n";
        cout << WHITE  << "  11. Rankings\n";
        cout << WHITE  << "  12. Department Summary\n";
        cout << WHITE  << "  13. Dashboard\n";

        cout << CYAN   << "\n  ─ SYSTEM ───────────────────────────────\n" << RESET;
        cout << WHITE  << "  14. Backup Data\n";
        cout << WHITE  << "  15. Restore Backup\n";
        cout << WHITE  << "  16. Delete ALL Records\n";
        cout << WHITE  << "  17. Change Password\n";
        cout << B_RED  << "   0. Exit\n" << RESET;

        cout << "\n";
        choice = getIntInRange("  >> Enter choice: ", 0, 17);

        clearScreen();

        switch (choice) {
            case  1: mgr.addStudent();      break;
            case  2: mgr.displayAll();      break;
            case  3: mgr.searchByName();    break;
            case  4: mgr.searchByRegNo();   break;
            case  5: mgr.editStudent();     break;
            case  6: mgr.deleteStudent();   break;
            case  7: mgr.filterByGrade();   break;
            case  8: mgr.filterPassFail();  break;
            case  9: mgr.statistics();      break;
            case 10: mgr.performanceBands(); break;
            case 11: mgr.showRankings();    break;
            case 12: mgr.deptSummary();     break;
            case 13: mgr.dashboard();       break;
            case 14: mgr.backup();          break;
            case 15: mgr.restore();         break;
            case 16: mgr.deleteAll();       break;
            case 17: user.changePassword(); break;
            case  0:
                cout << B_CYAN << "\n  Goodbye! Data saved.\n\n" << RESET;
                break;
        }

        if (choice != 0) pause();

    } while (choice != 0);

    return 0;
}
