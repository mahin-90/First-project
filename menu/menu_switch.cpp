#include<iostream>
#include<string>
#include "header.h"
#define nl "\n"
using namespace std;

void main_menu_switch()
{
    cout<<"Choose an option:";
    int a;
    cin>>a;
    switch(a)
    {
        case 1 :
            sign_in();
            break;
        case 2 :
            sign_up();
            break;
        case 3 :
            delete_user();
            break;
        case 4:
            verify_admin();
            break;
        case 5 :
            clear_screen();
            return;
        default:
            cout<<"Invalid Input"<<nl;
            cout<<a;
            main_menu_switch();
            break;
    }
}
void dashboad_switch()
{
    cout<<"Choose an option:";
    int a;
    cin>>a;
    switch(a)
    {
        case 1 :
            view_semesters();
            clear_screen();
            dashboad(current.name,current.id,0,0);
            break;
        case 2 :
            
            break;
        case 3 :
            // view_current_semester();
            break;
        case 4 :
            edit_marks();
            dashboad(current.name,current.id,0,0);
            break;
        case 5 :
            clear_screen();
            main_menu();
            break;
        default:
            cout<<"Invalid Input "<<nl;
            dashboad_switch();
            break;
    }
}