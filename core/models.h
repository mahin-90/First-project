#ifndef MODELS_H
#define MODELS_H

#include <algorithm>
#include <string>
#include <vector>

class Mark {
public:
    int semester = 0;
    int ctType = 0;   // 1=average, 2=highest, 3=sum
    std::string code;
    // CT1, CT2, Mid, Assignment, Attendance, Final, Direct total
    float v[7] = {-1, -1, -1, -1, -1, -1, -1};

    float total() const {
        if (v[6] >= 0) return v[6];
        float a = std::max(v[0], 0.0f), b = std::max(v[1], 0.0f);
        float sum = ctType == 3 ? a + b
                  : ctType == 2 ? std::max(a, b)
                  : (a + b) / 2;
        for (int i = 2; i < 6; i++) sum += std::max(v[i], 0.0f);
        return sum;
    }

    bool complete() const {
        if (v[6] >= 0) return true;
        for (int i = 0; i < 6; i++)
            if (v[i] < 0) return false;
        return true;
    }
};

class student {
public:
    int id = 0;
    std::string name, password;
    std::vector<Mark> marks;

    Mark &getMark(int sem, const std::string &code) {
        for (Mark &m : marks)
            if (m.semester == sem && m.code == code) return m;
        Mark m;
        m.semester = sem;
        m.code = code;
        marks.push_back(m);
        return marks.back();
    }
};

class course {
public:
    int semester = 0;
    float credit = 0;   // was "cadit"
    std::string code, name, teacher;
};

#endif