#include "suggestion.h"
#include "gpa.h"

Suggestion makeSuggestion(const student &s, const std::vector<course> &courses) {
    Suggestion result;
    for (const course &c : courses)
        result.semester = std::max(result.semester, c.semester);

    float credits = 0;   // all completed credits

    for (const course &c : courses) {
        float total = 0, best = 100;

        for (const Mark &m : s.marks) {
            if (m.semester != c.semester || m.code != c.code) continue;
            total = m.total();

            Mark full = m;   // fill empty parts with full marks
            float ctMax = m.ctType == 3 ? 7.5f : 15.0f;
            float limit[6] = {ctMax, ctMax, 30, 10, 5, 40};
            for (int i = 0; i < 6; i++)
                if (full.v[i] < 0) full.v[i] = limit[i];
            best = full.total();

            if (m.complete()) {
                float g = gradePoint(total);
                credits += c.credit;
                if (g < 3.75f)
                    result.advice.push_back({c.code, g == 0, (4 - g) * c.credit});
            }
        }
        if (c.semester == result.semester)
            result.progress.push_back({c.code, total, best});
    }

    for (Advice &a : result.advice) a.gain /= credits;
    std::sort(result.advice.begin(), result.advice.end(),
              [](const Advice &a, const Advice &b) { return a.gain > b.gain; });
    return result;
}