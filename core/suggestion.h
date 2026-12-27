#ifndef SUGGESTION_H
#define SUGGESTION_H

#include <string>
#include <vector>
#include "models.h"

struct CourseProgress {
    std::string code;
    float total;   // marks so far
    float best;    // highest still possible
};

struct Advice {
    std::string code;
    bool retake;   // false = improve
    float gain;    // possible CGPA increase
};

struct Suggestion {
    int semester = 0;   // running semester, 0 = no courses
    std::vector<CourseProgress> progress;
    std::vector<Advice> advice;
};

Suggestion makeSuggestion(const student &s, const std::vector<course> &courses);

#endif