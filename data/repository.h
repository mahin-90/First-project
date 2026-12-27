#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>
#include <vector>
#include "../core/models.h"

class Repository {
public:
    virtual ~Repository() = default;

    // Students
    virtual bool addStudent(int id, const std::string &name,
                            const std::string &password) = 0;
    virtual bool checkLogin(int id, const std::string &password) = 0;
    virtual bool loadStudent(int id, student &out) = 0;   // includes marks
    virtual bool deleteStudent(int id) = 0;
    virtual bool saveMark(int studentId, const Mark &m) = 0;

    // Admin
    virtual bool checkAdmin(const std::string &password) = 0;
    virtual bool setAdminPassword(const std::string &password) = 0;
    virtual bool resetPassword(int, const std::string &) { return false; }
    virtual std::vector<student> loadUsers() { return {}; }   // id and name only

    // Courses
    virtual std::vector<course> loadCourses() = 0;
    virtual bool addCourse(const course &c) = 0;
    virtual bool deleteSemester(int semester) = 0;
};

#endif