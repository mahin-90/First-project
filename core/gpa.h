#ifndef GPA_H
#define GPA_H

#include <vector>
#include "models.h"

float gradePoint(float total);

// semester = 0 means all semesters (CGPA).
// Returns -1 if there are no completed courses.
float calcGpa(const student &s, const std::vector<course> &courses,
              int semester, float &passedCredits);

#endif