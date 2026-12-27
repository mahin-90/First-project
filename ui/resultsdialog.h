#ifndef RESULTSDIALOG_H
#define RESULTSDIALOG_H

#include <QDialog>
#include <vector>
#include "../core/models.h"

class QComboBox;
class QLabel;
class QTableWidget;

class ResultsDialog : public QDialog {
public:
    ResultsDialog(const student &s, const std::vector<course> &courses,
                  QWidget *parent = nullptr);

private:
    void refresh();

    student current;
    std::vector<course> courses;

    QComboBox *semesterBox;
    QTableWidget *table;
    QLabel *gpaLabel;
};

#endif