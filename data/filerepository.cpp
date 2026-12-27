#include "filerepository.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

// '|' and new lines would break the file format
static bool isSafe(const std::string &text) {
    return text.find_first_of("|\r\n") == std::string::npos;
}

FileRepository::FileRepository(const std::string &folder) : folder(folder) {
    fs::create_directories(folder);
}

std::string FileRepository::studentPath(int id) const {
    return folder + "/" + std::to_string(id) + ".txt";
}

std::string FileRepository::coursePath() const {
    return folder + "/courses.txt";
}

bool FileRepository::writeStudent(const student &s) {
    std::ofstream file(studentPath(s.id));
    file << s.name << '\n' << s.password << '\n';
    for (const Mark &m : s.marks) {
        file << m.semester << ' ' << m.code << '|' << m.ctType;
        for (float x : m.v) file << ' ' << x;
        file << '\n';
    }
    file.flush();
    return file.good();
}

bool FileRepository::addStudent(int id, const std::string &name,
                                const std::string &password) {
    if (fs::exists(studentPath(id))) return false;
    if (name.empty() || password.empty()) return false;
    if (!isSafe(name) || !isSafe(password)) return false;

    student s;
    s.id = id;
    s.name = name;
    s.password = password;
    return writeStudent(s);
}

bool FileRepository::loadStudent(int id, student &out) {
    std::ifstream file(studentPath(id));
    if (!file) return false;

    student s;
    s.id = id;
    std::getline(file, s.name);
    std::getline(file, s.password);

    Mark m;
    while (file >> m.semester) {
        std::getline(file >> std::ws, m.code, '|');
        file >> m.ctType;
        for (float &x : m.v) file >> x;
        if (!file) break;
        s.marks.push_back(m);
    }
    out = s;
    return true;
}

bool FileRepository::checkLogin(int id, const std::string &password) {
    student s;
    return loadStudent(id, s) && s.password == password;
}

bool FileRepository::deleteStudent(int id) {
    std::error_code error;
    return fs::remove(studentPath(id), error);
}

bool FileRepository::saveMark(int studentId, const Mark &m) {
    student s;
    if (!loadStudent(studentId, s)) return false;
    s.getMark(m.semester, m.code) = m;
    return writeStudent(s);
}

std::vector<course> FileRepository::loadCourses() {
    std::vector<course> list;
    std::ifstream file(coursePath());
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream in(line);
        std::string semester, credit;
        course c;
        std::getline(in, semester, '|');
        std::getline(in, c.code, '|');
        std::getline(in, c.name, '|');
        std::getline(in, c.teacher, '|');
        std::getline(in, credit);
        try {
            c.semester = std::stoi(semester);
            c.credit = std::stof(credit);
        } catch (const std::exception &) {
            continue;   // skip a damaged line
        }
        list.push_back(c);
    }

    std::stable_sort(list.begin(), list.end(),
                     [](const course &a, const course &b) {
                         return a.semester < b.semester;
                     });
    return list;
}

bool FileRepository::addCourse(const course &c) {
    if (c.code.empty() || c.credit <= 0) return false;
    if (!isSafe(c.code) || !isSafe(c.name) || !isSafe(c.teacher)) return false;

    for (const course &old : loadCourses())
        if (old.semester == c.semester && old.code == c.code) return false;

    std::ofstream file(coursePath(), std::ios::app);
    file << c.semester << '|' << c.code << '|' << c.name << '|'
         << c.teacher << '|' << c.credit << '\n';
    file.flush();
    return file.good();
}

bool FileRepository::deleteSemester(int semester) {
    std::vector<course> courses = loadCourses();
    const std::string temp = folder + "/temp.txt";
    bool found = false;

    std::ofstream out(temp);
    for (const course &c : courses) {
        if (c.semester == semester) {
            found = true;
            continue;
        }
        out << c.semester << '|' << c.code << '|' << c.name << '|'
            << c.teacher << '|' << c.credit << '\n';
    }
    out.close();

    std::error_code error;
    if (!found || !out) {
        fs::remove(temp, error);
        return false;
    }
    fs::rename(temp, coursePath(), error);
    return !error;
}
bool FileRepository::checkAdmin(const std::string &password) {
    std::ifstream file(folder + "/admin.txt");
    std::string saved;
    if (!std::getline(file, saved)) saved = "admin";   // first run
    return password == saved;
}

bool FileRepository::setAdminPassword(const std::string &password) {
    if (password.empty() || !isSafe(password)) return false;
    std::ofstream file(folder + "/admin.txt");
    file << password << '\n';
    file.flush();
    return file.good();
}