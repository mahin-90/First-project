#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
#define ql cout<<"==============================================="<<nl
using namespace std;

void main_menu()
{
    ql;
    cout<<"          "<<"GPA Tracker"<<nl;
    ql;
    cout<<nl<<nl;
    cout<<"1.Sign In"<<nl;
    cout<<"2.Sign Up"<<nl;
    cout<<"3.Delete Account"<<nl;
    cout<<"4.Admin Panel"<<nl;
    cout<<"5.Exit"<<nl;
    cout<<nl<<nl;
    main_menu_switch();
}
void dashboad()
{
    float cedit; //will be edited in calc_gpa with pointer
    string a = current.name;
    int id = current.id;
    float cgpa = calc_gpa(0,cedit);
    
    ql;
    cout<<"   \t\t  "<<a<<nl;
    cout<<"   \t\t ID: "<<id<<nl;
    ql;
    cout<<nl<<nl;
    cout<<"Currrent CGPA: "<<cgpa<<nl;
    cout<<"Completed Credit:"<<cedit<<nl;
    cout<<nl;
    cout<<"1.View All Semester"<<nl;
    cout<<"2.View All Semester Result"<<nl;
    cout<<"3.View Current Semester Result"<<nl;
    cout<<"4.Edit/Update Mark"<<nl;
    cout<<"5.Suggestion"<<nl;
    cout<<"6.Sign Out "<<nl;
    cout<<nl<<nl;
    dashboad_switch();
}
void verify_admin()
{
    clear_screen();
    string pass;
    cout << "Admin password: ";
    cin >> pass;
    admin_panel(pass);
}
void press_enter()
{
    cout<<nl<<"Press enter to continue.."<<nl;
    cin.ignore();
    cin.get();
}
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void print_need(string label, float target, float total, float best) {
    cout << "  " << label << ": ";
    if (total >= target) cout << "done\n";
    else if (best < target) cout << "not possible\n";
    else cout<< target - total << "\n";
}

void suggestion() {
    auto courses = course::loadAll();   // sorted by semester
    if (courses.empty()) {
        cout << "No courses\n";
        return;
    }
    int running = courses.back().semester;
    cout << "\n--- Semester " << running << " ---\n";

    float credits = 0;                         // all completed credits
    vector<pair<float, string>> list;          // lost points, text

    for (auto c : courses) {
        float total = 0, best = 100;
        for (auto &m : current.marks) {
            if (m.semester != c.semester || m.code != c.code) continue;
            total = m.total();

            auto b = m;                        // copy, fill empty with full
            float ctMax = m.ctType == 3 ? 7.5 : 15;
            float limit[6] = {ctMax, ctMax, 30, 10, 5, 40};
            for (int i = 0; i < 6; i++)
                if (b.v[i] < 0) b.v[i] = limit[i];
            best = b.total();

            if (m.complete()) {
                float g = gradePoint(total);
                credits += c.cadit;
                if (g < 4) {
                    string type = g == 0 ? "Retake " : "Improve ";
                    list.push_back({(4 - g) * c.cadit, type + c.code});
                }
            }
        }
        if (c.semester == running) {
            cout << c.code << ": " << total << '\n';
            if(total<80)
            print_need("For A+", 80, total, best);
            if(total<40)
            print_need("To pass", 40, total, best);
            cout<<nl;
        }
    }

    cout << "\n--- Improve / Retake ---\n";
    sort(list.rbegin(), list.rend());          // biggest first
    for (auto &x : list)
        printf("%s  (CGPA +%.2f)\n", x.second.c_str(), x.first / credits);
    if (list.empty()) cout << "Nothing to suggest\n";
}