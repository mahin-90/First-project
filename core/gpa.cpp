#include "gpa.h"

float gradePoint(float total) {
    if (total >= 80) return 4.00f;
    if (total >= 75) return 3.75f;
    if (total >= 70) return 3.50f;
    if (total >= 65) return 3.25f;
    if (total >= 60) return 3.00f;
    if (total >= 55) return 2.75f;
    if (total >= 50) return 2.50f;
    if (total >= 45) return 2.25f;
    if (total >= 40) return 2.00f;
    return 0.0f;
}

float calcGpa(const student &s, const std::vector<course> &courses,
              int semester, float &passedCredits) {
    float points = 0, credits = 0;
    passedCredits = 0;

    for (const course &c : courses) {
        if (semester != 0 && c.semester != semester) continue;

        for (const Mark &m : s.marks) {
            if (m.semester != c.semester || m.code != c.code) continue;
            if (!m.complete()) continue;

            float g = gradePoint(m.total());
            points += g * c.credit;
            credits += c.credit;
            if (g > 0) passedCredits += c.credit;
        }
    }
    return credits > 0 ? points / credits : -1;
}