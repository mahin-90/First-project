#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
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