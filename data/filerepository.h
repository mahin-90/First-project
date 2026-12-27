#ifndef FILEREPOSITORY_H
#define FILEREPOSITORY_H

#include "repository.h"

class FileRepository : public Repository {
public:
    bool checkAdmin(const std::string &password) override;
    bool setAdminPassword(const std::string &password) override;
    explicit FileRepository(const std::string &folder);

    bool addStudent(int id, const std::string &name,
                    const std::string &password) override;
    bool checkLogin(int id, const std::string &password) override;
    bool loadStudent(int id, student &out) override;
    bool deleteStudent(int id) override;
    bool saveMark(int studentId, const Mark &m) override;

    std::vector<course> loadCourses() override;
    bool addCourse(const course &c) override;
    bool deleteSemester(int semester) override;

private:
    std::string folder;

    std::string studentPath(int id) const;
    std::string coursePath() const;
    bool writeStudent(const student &s);
};

#endif