#ifndef SQLREPOSITORY_H
#define SQLREPOSITORY_H

#include <QString>
#include "repository.h"

class SqlRepository : public Repository {
public:
    std::vector<student> loadUsers() override;
    bool resetPassword(int id, const std::string &password) override;
    explicit SqlRepository(const QString &databasePath);

    bool isOpen() const { return ok; }
    void importTextFiles(const QString &folder);   // runs only once

    bool addStudent(int id, const std::string &name,
                    const std::string &password) override;
    bool checkLogin(int id, const std::string &password) override;
    bool loadStudent(int id, student &out) override;
    bool deleteStudent(int id) override;
    bool saveMark(int studentId, const Mark &m) override;

    bool checkAdmin(const std::string &password) override;
    bool setAdminPassword(const std::string &password) override;

    std::vector<course> loadCourses() override;
    bool addCourse(const course &c) override;
    bool deleteSemester(int semester) override;

private:
    bool ok = false;
};

#endif