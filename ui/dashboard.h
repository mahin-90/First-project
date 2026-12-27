#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>
#include <vector>
#include "../core/models.h"

class Dashboard : public QDialog {
public:
    enum { EditMarks = 2 };
    Dashboard(const student &s, const std::vector<course> &courses,
              QWidget *parent = nullptr);
};

#endif