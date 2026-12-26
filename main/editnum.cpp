#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
#define ql cout<<"==============================================="<<nl
using namespace std;

student current;
float readNumber() {
    float x;
    if (cin >> x) return x;
    if (cin.eof()) exit(0);
    cin.clear();
    cin.ignore(1000, '\n');
    return -1;
}

void edit_marks() {
    
    cout << "Semester: ";
    int sem = readNumber();

    vector<string> codes;
    for (course c : course::loadAll())
        if (c.semester == sem) codes.push_back(c.code);
    if (codes.empty()) {
        cout << "No courses in this semester\n";
        press_enter();
        clear_screen();
        return;
    }

    for (int i = 0; i < codes.size(); i++)
        cout << i + 1 << '.' << codes[i] << '\n';
    cout << "Course: ";
    int pick = readNumber();
    if (pick < 1 || pick > codes.size()) return;

    Mark &m = current.getMark(sem, codes[pick - 1]);
    string label[7] = {"CT 1", "CT 2", "Mid", "Assignment/Presentation",
                       "Attendance", "Final", "Total (direct)"};

    while (true) {
        clear_screen();
        cout << '\n' << codes[pick - 1] << " = " << m.total() << '\n';
        for (int i = 0; i < 7; i++) {
            cout << i + 1 << '.' << label[i] << ": ";
            if (m.v[i] < 0) cout << "-\n";
            else cout << m.v[i] << '\n';
        }
        cout << "8.Change CT rule\n9.Clear a mark\n0.Back\nChoice: ";
        int ch = readNumber();
        if (ch == 0) { clear_screen();
            return;
        }
        if (ch < 1 || ch > 9) continue;

        if(ch==9)
        {
            cout<<"Which one to clear (1-7): ";
            int n = readNumber();
            if(n>=1 && n<=7)
            {
                m.v[n-1] = -1;
                current.save();
            }
            continue;
        }

        if (ch == 8 || (ch <= 2 && m.ctType == 0)) {
            cout << "1.Average (15 each)  2.Highest (15 each)  3.Sum (7.5 each): ";
            int type = readNumber();
            if (type < 1 || type > 3) continue;
            m.ctType = type;
            m.v[0] = m.v[1] = -1;   // enter CT marks again
            current.save();
            if (ch == 8) continue;
        }

        float ctMax = m.ctType == 3 ? 7.5 : 15;
        float limit[7] = {ctMax, ctMax, 30, 10, 5, 40, 100};

        cout << "Mark (out of " << limit[ch - 1] << "): ";
        float x = readNumber();
        if (x < 0 || x > limit[ch - 1]) {
            cout << "Invalid mark\n";
            continue;
        }
        m.v[ch - 1] = x;
        if (ch != 7) m.v[6] = -1;   // use the parts again
        current.save();
    }
}

float gradePoint(float m) {
    if (m >= 80) return 4.00;
    if (m >= 75) return 3.75;
    if (m >= 70) return 3.50;
    if (m >= 65) return 3.25;
    if (m >= 60) return 3.00;
    if (m >= 55) return 2.75;
    if (m >= 50) return 2.50;
    if (m >= 45) return 2.25;
    if (m >= 40) return 2.00;
    return 0;
}

// sem = 0 means all semesters (CGPA)
float calc_gpa(int sem, float &passed) {
    float points = 0, credits = 0;
    passed = 0;
    for (auto c : course::loadAll()) {
        if (sem != 0 && c.semester != sem) continue;
        for (auto &m : current.marks) {
            if (m.semester != c.semester || m.code != c.code) continue;
            bool complete = true;
            for (int i = 0; i < 6; i++)
                if (m.v[i] < 0) complete = false;
            if (!complete && m.v[6] < 0) continue;

            float g = gradePoint(m.total());
            points += g * c.cadit;
            credits += c.cadit;
            if (g > 0) passed += c.cadit;
        }
    }
    return credits > 0 ? points / credits : -1;
}
void print_sgpa(int sem) {
    float passed;
    float g = calc_gpa(sem, passed);
    if (g >= 0) printf("SGPA: %.2f\n", g);
    else cout << "SGPA: -\n";
}

void view_all_result() {
    int sem = -1;
    for (auto c : course::loadAll()) {
        if (c.semester != sem) {
            if (sem != -1) print_sgpa(sem);
            sem = c.semester;
            cout << "\n--- Semester " << sem << " ---\n";
        }
        cout << c.code << ": ";
        bool done = false;
        for (auto &m : current.marks)
            if (m.semester == sem && m.code == c.code && m.complete()) {
                cout << m.total();
                done = true;
            }
        if (!done) cout << "Incomplete";
        cout << '\n';
    }
    if (sem != -1) print_sgpa(sem);
}

void view_semester_result() {
    clear_screen();
    cout << "Semester: ";
    int sem = readNumber();
    ql;
    cout << "\t\t Semester " << sem << "\n";
    ql;
    string label[7] = {"CT1", "CT2", "Mid", "Assignment",
                       "Attendance", "Final", "Direct total"};

    for (auto c : course::loadAll()) {
        if (c.semester != sem) continue;
        cout << '\n' << c.code << '\n';
        bool found = false;
        for (auto &m : current.marks)
            if (m.semester == sem && m.code == c.code) {
                for (int i = 0; i < 7; i++)
                {
                    if (m.v[i] >= 0)
                        cout << "  " << label[i] << ": " << m.v[i] << '\n';
                }
                        cout << "  Total: " << m.total() << '\n';
                found = true;
            }
        if (!found) cout << "  No marks\n";
    }
    cout<<nl;
    ql;
    print_sgpa(sem);
    ql;
    cout<<nl;
}