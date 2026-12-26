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
void dashboad(string a,int id,float cgpa,float cedit)
{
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
    cout<<"5.Sign Out "<<nl;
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
