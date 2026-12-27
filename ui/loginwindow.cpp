#include "loginwindow.h"

#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

#include "admindialog.h"
#include "passworddialog.h"

LoginWindow::LoginWindow(Repository &repo, QWidget *parent)
    : QDialog(parent), repo(repo)
{
    setWindowTitle("GPA Tracker");
    resize(480, 240);

    auto *tabs = new QTabWidget;
    auto *idRule = new QIntValidator(1, 999999999, this);

    // Sign In tab
    auto *inPage = new QWidget;
    auto *inForm = new QFormLayout(inPage);
    inId = new QLineEdit;
    inPassword = new QLineEdit;
    inId->setValidator(idRule);
    inPassword->setEchoMode(QLineEdit::Password);
    auto *inButton = new QPushButton("Sign In");
    inForm->addRow("ID:", inId);
    inForm->addRow("Password:", inPassword);
    inForm->addRow(inButton);
    tabs->addTab(inPage, "Sign In");

    // Sign Up tab
    auto *upPage = new QWidget;
    auto *upForm = new QFormLayout(upPage);
    upId = new QLineEdit;
    upName = new QLineEdit;
    upPassword = new QLineEdit;
    upId->setValidator(idRule);
    upPassword->setEchoMode(QLineEdit::Password);
    auto *upButton = new QPushButton("Sign Up");
    upForm->addRow("ID:", upId);
    upForm->addRow("Name:", upName);
    upForm->addRow("Password:", upPassword);
    upForm->addRow(upButton);
    tabs->addTab(upPage, "Sign Up");

    // // Delete Account tab
    // auto *delPage = new QWidget;
    // auto *delForm = new QFormLayout(delPage);
    // auto *delId = new QLineEdit;
    // auto *delPassword = new QLineEdit;
    // delId->setValidator(idRule);
    // delPassword->setEchoMode(QLineEdit::Password);
    // auto *deleteButton = new QPushButton("Delete Account");
    // delForm->addRow("ID:", delId);
    // delForm->addRow("Password:", delPassword);
    // delForm->addRow(deleteButton);
    // tabs->addTab(delPage, "Delete Account");

    // connect(deleteButton, &QPushButton::clicked, this,
    //         [this, delId, delPassword] {
    //     int id = delId->text().toInt();

    //     if (id <= 0 || !this->repo.checkLogin(id, delPassword->text().toStdString())) {
    //         QMessageBox::warning(this, "Delete Account", "Wrong ID or password.");
    //         return;
    //     }

    //     auto answer = QMessageBox::question(this, "Delete Account",
    //         "Delete this account and all its marks? This can't be undone.");
    //     if (answer != QMessageBox::Yes) return;

    //     if (this->repo.deleteStudent(id)) {
    //         delId->clear();
    //         delPassword->clear();
    //     } else {
    //         QMessageBox::warning(this, "Delete Account",
    //                              "Could not delete the account.");
    //     }
    // });

    // Admin tab
    auto *adminPage = new QWidget;
    auto *adminForm = new QFormLayout(adminPage);
    auto *adminPassword = new QLineEdit;
    adminPassword->setEchoMode(QLineEdit::Password);
    auto *adminButton = new QPushButton("Open Admin Panel");
    auto *forgotButton = new QPushButton("Forgot password?");
    adminForm->addRow("Password:", adminPassword);
    adminForm->addRow(adminButton);
    adminForm->addRow(forgotButton);
    tabs->addTab(adminPage, "Admin");

    connect(adminButton, &QPushButton::clicked, this, [this, adminPassword] {
        if (!this->repo.checkAdmin(adminPassword->text().toStdString())) {
            QMessageBox::warning(this, "Admin", "Wrong password.");
            return;
        }
        adminPassword->clear();
        AdminDialog admin(this->repo, this);
        admin.exec();
    });
    connect(forgotButton, &QPushButton::clicked, this,
            [this] { changeAdminPassword(this->repo, true, this); });

    // // Delete Account (uses the Sign In fields)
    // auto *deleteButton = new QPushButton("Delete Account");
    // deleteButton->setAutoDefault(false);
    // inForm->addRow(deleteButton);

    // connect(deleteButton, &QPushButton::clicked, this, [this] {
    //     int id = inId->text().toInt();

    //     if (id <= 0 || !this->repo.checkLogin(id, inPassword->text().toStdString())) {
    //         QMessageBox::warning(this, "Delete Account",
    //                              "Enter your correct ID and password first.");
    //         return;
    //     }

    //     auto answer = QMessageBox::question(this, "Delete Account",
    //         "Delete this account and all its marks? This can't be undone.");
    //     if (answer != QMessageBox::Yes) return;

    //     if (this->repo.deleteStudent(id)) {
    //         inId->clear();
    //         inPassword->clear();
    //     } else {
    //         QMessageBox::warning(this, "Delete Account",
    //                              "Could not delete the account.");
    //     }
    // });

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(tabs);

    connect(inButton, &QPushButton::clicked, this, [this] { signIn(); });
    connect(upButton, &QPushButton::clicked, this, [this] { signUp(); });
}

void LoginWindow::signIn()
{
    int id = inId->text().toInt();

    if (id > 0 && repo.checkLogin(id, inPassword->text().toStdString())) {
        loggedInId = id;
        accept();   // closes the window with success
    } else {
        QMessageBox::warning(this, "Sign In", "Wrong ID or password.");
    }
}

void LoginWindow::signUp()
{
    int id = upId->text().toInt();
    std::string name = upName->text().trimmed().toStdString();
    std::string password = upPassword->text().toStdString();

    if (id > 0 && repo.addStudent(id, name, password)) {
        QMessageBox::information(this, "Sign Up",
                                 "Account created. You can sign in now.");
        upId->clear();
        upName->clear();
        upPassword->clear();
    } else {
        QMessageBox::warning(this, "Sign Up",
            "Could not create the account. Fill in every field, "
            "don't use '|', and use an ID that isn't taken.");
    }
}