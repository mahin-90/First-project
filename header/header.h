#ifndef HEADER_H
#define HEADER_H
#include<string>
#include<fstream>
#include<vector>
using namespace std;



void main_menu();
void main_menu_switch();
void dashboad_switch();
void dashboad(string a,int id,float cgpa,float cedit);
void sign_up();
void sign_in();
void delete_user();
void press_enter();
void clear_screen();
void add_semester();
void view_semesters();
void delete_semester();
void admin_panel(string pass);
void verify_admin();

class student{
public:
    int id;
    string name,password;
    bool exists()
    {
        ifstream file("data/" + to_string(id) + ".txt");
        return file.good();
    }
    bool save()
    {
        ofstream file("data/" + to_string(id) + ".txt");
        file << name <<'\n'<< password <<'\n';
        return file.good();
    }
    bool load()
    {
        ifstream file("data/" + to_string(id) + ".txt");
        if(!file) return false;
        getline(file,name);
        getline(file,password);
        return true;
    }
    bool erase(string pass)
    {
        if(pass != password) return 0;
        string path = "data/" + to_string(id) + ".txt";
        return remove(path.c_str()) == 0;
    }

};

class course{
public:
    int semester;
    float cadit;
    string code,name,teacher;
    bool save()
    {
        ofstream file("data/courses.txt", ios::app);
        file<<semester<<'|'<< code <<'|'<< name <<'|'<< teacher <<'|'<< cadit << '\n';
        return file.good();
    }
       static vector<course> loadAll() {
        vector<course> list;
        ifstream file("data/courses.txt");
        course c;
        string sem, cr;

        while (getline(file, sem, '|')) {
            getline(file, c.code, '|');
            getline(file, c.name, '|');
            getline(file, c.teacher, '|');
            getline(file, cr);
            c.semester = stoi(sem);   // text to int
            c.cadit = stof(cr);      // text to float
            list.push_back(c);
        }
        return list;
    }
};

#endif
