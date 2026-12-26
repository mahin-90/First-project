#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
#define ql cout<<"==============================================="<<nl
using namespace std;

void sign_up()
{
    student s;
    cout<<"ID:  ";
    cin>>s.id;
    if(s.exists())
    {
        cout<<"This ID is already used\n";
        press_enter(),clear_screen();
        return;
    }
    cout<<"Name:  ";
    getline(cin>>ws,s.name);
    cout<<"Password:  ";
    cin>>s.password;
    if(s.save()) cout<<"Sign up successful",press_enter(),clear_screen(),main_menu();
    else cout<<"Something went worng",press_enter(),clear_screen();
}
void sign_in()
{
    student s;
    string pass;
    cout<<"ID: ";
    cin>> s.id;
    cout<<"Password: ";
    cin>>pass;
    if(s.load() && pass == s.password)
    {
        current = s;
        clear_screen();
        dashboad(s.name,s.id,0,0);
    }
    else
    {
        cout<<"Wrong Id or Password\n";
        press_enter();
        clear_screen();
        main_menu();
    }
}
void delete_user() {
    student s;
    string pass;
    char confirm;

    cout << "ID: ";
    cin >> s.id;
    cout << "Password: ";
    cin >> pass;

    if (!s.load() || pass != s.password) {
        cout << "Wrong ID or password\n";
        press_enter();
        clear_screen();
        return;
    }

    cout << "Delete this account? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' && s.erase(pass))
        {
            cout << "Account deleted\n";
            press_enter();
            clear_screen();
            main_menu();
        }
    else
        cout << "Not deleted\n",press_enter(),clear_screen();
}
void admin_panel(string pass) {
    string choice;

    if (pass != "mahin") {
        cout << "Wrong password\n";
        press_enter();
        clear_screen();
        main_menu();
    }

    
    clear_screen();
    cout << "\n1.Add Semester\n2.Delete Semester\n"
        << "3.View Semesters\n4.Back\n";
    cout<<nl<<"Choose an option:"<<nl;
    if (!(cin >> choice) || choice == "4")
    { 
        clear_screen();
        main_menu();
    }

    if (choice == "1") add_semester(),clear_screen(),admin_panel(pass);
    else if (choice == "2") delete_semester(),clear_screen(),admin_panel(pass);
    else if (choice == "3") view_semesters(),press_enter(),clear_screen(),admin_panel(pass);
    else if (choice == "4") clear_screen();
    else cout << "Invalid choice\n";
    
}
