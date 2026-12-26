#ifndef HEADER_H
#define HEADER_H
#include<string>
#include<fstream>
#include<vector>
#include<algorithm>
using namespace std;



void main_menu();
void main_menu_switch();
void dashboad_switch();
void dashboad();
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
void edit_marks();
void view_all_result();
void view_semester_result();
void suggestion();

float readNumber();
float gradePoint(float m);
float calc_gpa(int sem, float &passed);

class Mark {
public:
    int semester, ctType = 0;   // 1=average, 2=highest, 3=sum
    string code;
    // CT1, CT2, Mid, Assignment, Attendance, Final, Total
    float v[7] = {-1, -1, -1, -1, -1, -1, -1};

    float total() {
        if (v[6] >= 0) return v[6];
        float a = max(v[0], 0.0f), b = max(v[1], 0.0f);
        float sum = ctType == 3 ? a + b : ctType == 2 ? max(a, b) : (a + b) / 2;
        for (int i = 2; i < 6; i++) sum += max(v[i], 0.0f);
        return sum;
    }
    bool complete() {
    if (v[6] >= 0) return true;
    for (int i = 0; i < 6; i++)
        if (v[i] < 0) return false;
    return true;
    }

};

class student {
public:
    int id;
    string name, password;
    vector<Mark> marks;

    bool exists() {
        ifstream file("data/" + to_string(id) + ".txt");
        return file.good();
    }

    bool save() {
        ofstream file("data/" + to_string(id) + ".txt");
        file << name << '\n' << password << '\n';
        for (Mark m : marks) {
            file << m.semester << ' ' << m.code << '|' << m.ctType;
            for (float x : m.v) file << ' ' << x;
            file << '\n';
        }
        return file.good();
    }

    bool load() {
        ifstream file("data/" + to_string(id) + ".txt");
        if (!file) return false;
        getline(file, name);
        getline(file, password);
        marks.clear();
        Mark m;
        while (file >> m.semester) {        // >> m.code >> m.ctType
            getline(file>>ws,m.code, '|');
            file>>m.ctType;
            for (float &x : m.v) file >> x;
            marks.push_back(m);
        }
        return true;
    }

    bool erase(string pass)
    {
        if(pass != password) return 0;
        string path = "data/" + to_string(id) + ".txt";
        return remove(path.c_str()) == 0;
    }

    Mark& getMark(int sem, string code) {
        for (Mark &m : marks)
            if (m.semester == sem && m.code == code) return m;
        Mark m;
        m.semester = sem;
        m.code = code;
        marks.push_back(m);
        return marks.back();
    }
};
// class student{
// public:
//     int id;
//     string name,password;
//     bool exists()
//     {
//         ifstream file("data/" + to_string(id) + ".txt");
//         return file.good();
//     }
//     bool save()
//     {
//         ofstream file("data/" + to_string(id) + ".txt");
//         file << name <<'\n'<< password <<'\n';
//         return file.good();
//     }
//     bool load()
//     {
//         ifstream file("data/" + to_string(id) + ".txt");
//         if(!file) return false;
//         getline(file,name);
//         getline(file,password);
//         return true;
//     }
//     bool erase(string pass)
//     {
//         if(pass != password) return 0;
//         string path = "data/" + to_string(id) + ".txt";
//         return remove(path.c_str()) == 0;
//     }

// };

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
        stable_sort(list.begin(),list.end(),
            [](const course &a, const course &b) {return a.semester<b.semester;});
        return list;
    }
};
extern student current;

#endif
