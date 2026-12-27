#ifndef MARKSDIALOG_H
#define MARKSDIALOG_H

#include <QDialog>
#include <vector>
#include "../data/repository.h"

class QComboBox;
class QLabel;
class QLineEdit;

class MarksDialog : public QDialog {
public:
    MarksDialog(Repository &repo, const student &s,
                const std::vector<course> &courses, QWidget *parent = nullptr);

private:
    void showCourse();
    void updateTotal();
    void save();
    Mark readForm(QString &error) const;

    Repository &repo;
    student current;
    std::vector<course> courses;

    QComboBox *courseBox, *ruleBox;
    QLineEdit *fields[7];
    QLabel *totalLabel;
};

#endif