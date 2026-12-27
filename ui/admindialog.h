#ifndef ADMINDIALOG_H
#define ADMINDIALOG_H

#include <QDialog>
#include "../data/repository.h"

class QLineEdit;
class QTableWidget;

class AdminDialog : public QDialog {
public:
    explicit AdminDialog(Repository &repo, QWidget *parent = nullptr);

private:
    void refresh();
    void addCourse();
    void deleteSemester();

    Repository &repo;
    QTableWidget *table;
    QLineEdit *semester, *code, *name, *teacher, *credit;
};

#endif