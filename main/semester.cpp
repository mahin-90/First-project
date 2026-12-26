#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
using namespace std;

void add_semester() {
    course c;
    int total;
    cout << "Semester number: ";
    cin >> c.semester;
    cout << "How many courses? ";
    cin >> total;

    for (int i = 0; i < total; i++) {
        cout << "Course code: ";
        getline(cin >> ws, c.code);
        // cin >> c.code;
        cout << "Course name: ";
        getline(cin >> ws, c.name);
        cout << "Teacher name: ";
        getline(cin >> ws, c.teacher);
        cout << "Credit: ";
        cin >> c.cadit;
        if(!cin)
        {
            cin.clear();
            cin.ignore(1000,'\n');
            cout<<"Ivalid Input, course not saved\n";
            press_enter();
            clear_screen();
            return;
        }
        c.save();

    }
    cout<<"Course Added Successfully";
    press_enter();
    clear_screen();
}

// void view_semesters() {
//     ifstream file("data/courses.txt");
//     string line;
//     while (getline(file, line))
//         cout << line << '\n';
// }
void view_semesters() {
    int sem = -1;
    for (auto c : course::loadAll()) {
        if (c.semester != sem) {
            sem = c.semester;
            cout << "\n--- Semester " << sem << " ---\n";
        }
        cout << c.code << " | " << c.name << " | " << c.teacher
             << " | " << c.cadit << '\n';
    }
}
void delete_semester() {
    string sem, line;
    cout << "Semester number to delete: ";
    cin >> sem;

    ifstream in("data/courses.txt");
    if (!in) {
        cout << "No courses saved yet\n";
        press_enter();
        return;
    }

    ofstream out("data/temp.txt");
    bool found = false;

    while (getline(in, line)) {
        if (line.substr(0, line.find('|')) == sem)
            found = true;          // skip this line
        else
            out << line << '\n';   // keep this line
    }
    in.close();
    out.close();

    if (!out || rename("data/temp.txt", "data/courses.txt") != 0)
        cout << "Could not delete\n",press_enter();
    else if (found)
        cout << "Semester deleted\n",press_enter(),clear_screen();
    else
        cout << "Semester not found\n",press_enter(),clear_screen();
}