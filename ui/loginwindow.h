#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include "../data/repository.h"

class QLineEdit;

class LoginWindow : public QDialog {
public:
    explicit LoginWindow(Repository &repo, QWidget *parent = nullptr);
    int studentId() const { return loggedInId; }

private:
    void signIn();
    void signUp();

    Repository &repo;
    int loggedInId = 0;

    QLineEdit *inId, *inPassword;
    QLineEdit *upId, *upName, *upPassword;
};

#endif