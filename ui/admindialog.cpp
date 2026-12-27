#include "admindialog.h"
#include "passworddialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QIntValidator>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QDialog>
#include <QDialogButtonBox>

AdminDialog::AdminDialog(Repository &repo, QWidget *parent)
    : QDialog(parent), repo(repo)
{
    setWindowTitle("Admin Panel");
    // resize(680, 560);
    resize(1050, 560);

    auto *layout = new QVBoxLayout(this);

    table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels(
        {"Semester", "Code", "Name", "Teacher", "Credit"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    auto *form = new QFormLayout;
    semester = new QLineEdit;
    code = new QLineEdit;
    name = new QLineEdit;
    teacher = new QLineEdit;
    credit = new QLineEdit;
    semester->setValidator(new QIntValidator(1, 20, this));
    form->addRow("Semester:", semester);
    form->addRow("Course code:", code);
    form->addRow("Course name:", name);
    form->addRow("Teacher:", teacher);
    form->addRow("Credit:", credit);
    layout->addLayout(form);

    auto *buttons = new QHBoxLayout;
    auto *add = new QPushButton("Add Course");
    auto *remove = new QPushButton("Delete Semester");
    auto *password = new QPushButton("Change Password");
    
    auto *deleteUser = new QPushButton("Delete Account");
    auto *reset = new QPushButton("Reset Password");
    auto *users = new QPushButton("View Users");
    auto *close = new QPushButton("Close");
    for (QPushButton *b : {add, remove, password, users, reset, deleteUser, close}) {
    //for (QPushButton *b : {add, remove, password, close}) {
        b->setAutoDefault(false);
        buttons->addWidget(b);
    }
    layout->addLayout(buttons);

    connect(add, &QPushButton::clicked, this, [this] { addCourse(); });
    connect(remove, &QPushButton::clicked, this, [this] { deleteSemester(); });
    connect(password, &QPushButton::clicked, this,
            [this] { changeAdminPassword(this->repo, false, this); });
    connect(close, &QPushButton::clicked, this, &QDialog::accept);

    connect(deleteUser, &QPushButton::clicked, this, [this] {
        QDialog dialog(this);
        dialog.setWindowTitle("Delete Account");
        dialog.resize(340, 150);

        auto *form = new QFormLayout(&dialog);
        auto *idField = new QLineEdit;
        auto *passwordField = new QLineEdit;
        idField->setValidator(new QIntValidator(1, 999999999, &dialog));
        passwordField->setEchoMode(QLineEdit::Password);
        form->addRow("User ID:", idField);
        form->addRow("User password:", passwordField);

        auto *box = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        form->addRow(box);
        connect(box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() != QDialog::Accepted) return;

        int id = idField->text().toInt();
        if (id <= 0 || !this->repo.checkLogin(id, passwordField->text().toStdString())) {
            QMessageBox::warning(this, "Delete Account", "Wrong ID or password.");
            return;
        }

        auto answer = QMessageBox::question(this, "Delete Account",
            QString("Delete account %1 and all its marks?").arg(id));
        if (answer == QMessageBox::Yes && !this->repo.deleteStudent(id))
            QMessageBox::warning(this, "Delete Account",
                                 "Could not delete the account.");
    });

    connect(reset, &QPushButton::clicked, this, [this] {
        QDialog dialog(this);
        dialog.setWindowTitle("Reset User Password");
        dialog.resize(340, 150);

        auto *form = new QFormLayout(&dialog);
        auto *idField = new QLineEdit;
        auto *passwordField = new QLineEdit;
        idField->setValidator(new QIntValidator(1, 999999999, &dialog));
        passwordField->setEchoMode(QLineEdit::Password);
        form->addRow("User ID:", idField);
        form->addRow("New password:", passwordField);

        auto *box = new QDialogButtonBox(
            QDialogButtonBox::Save | QDialogButtonBox::Cancel);
        form->addRow(box);
        connect(box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() != QDialog::Accepted) return;

        if (!this->repo.resetPassword(idField->text().toInt(),
                                      passwordField->text().toStdString()))
            QMessageBox::warning(this, "Reset Password",
                "Could not reset. Check the ID and enter a new password.");
    });

    connect(users, &QPushButton::clicked, this, [this] {
        std::vector<student> list = this->repo.loadUsers();

        QDialog dialog(this);
        dialog.setWindowTitle(QString("Users (%1)").arg(list.size()));
        dialog.resize(380, 400);

        auto *view = new QTableWidget(int(list.size()), 2);
        view->setHorizontalHeaderLabels({"ID", "Name"});
        view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        view->verticalHeader()->hide();
        view->setEditTriggers(QAbstractItemView::NoEditTriggers);

        for (int i = 0; i < int(list.size()); i++) {
            view->setItem(i, 0, new QTableWidgetItem(QString::number(list[i].id)));
            view->setItem(i, 1, new QTableWidgetItem(
                QString::fromStdString(list[i].name)));
        }

        auto *box = new QVBoxLayout(&dialog);
        box->addWidget(view);
        dialog.exec();
    });

    refresh();
}

void AdminDialog::refresh()
{
    std::vector<course> courses = repo.loadCourses();
    table->setRowCount(int(courses.size()));

    for (int i = 0; i < int(courses.size()); i++) {
        const course &c = courses[i];
        QStringList cells = {
            QString::number(c.semester),
            QString::fromStdString(c.code),
            QString::fromStdString(c.name),
            QString::fromStdString(c.teacher),
            QString::number(c.credit)
        };
        for (int col = 0; col < 5; col++)
            table->setItem(i, col, new QTableWidgetItem(cells[col]));
    }
}

void AdminDialog::addCourse()
{
    course c;
    c.semester = semester->text().toInt();
    c.code = code->text().trimmed().toStdString();
    c.name = name->text().trimmed().toStdString();
    c.teacher = teacher->text().trimmed().toStdString();
    c.credit = credit->text().toFloat();

    if (c.semester > 0 && repo.addCourse(c)) {
        code->clear();
        name->clear();
        teacher->clear();
        credit->clear();
        refresh();
    } else {
        QMessageBox::warning(this, "Add Course",
            "Could not add. Enter a semester, a code and a credit above 0, "
            "don't use '|', and don't repeat a code in one semester.");
    }
}

void AdminDialog::deleteSemester()
{
    int number = semester->text().toInt();
    if (number <= 0) {
        QMessageBox::warning(this, "Delete Semester",
                             "Type the semester number in the Semester box.");
        return;
    }

    auto answer = QMessageBox::question(this, "Delete Semester",
        QString("Delete all courses in semester %1?").arg(number));
    if (answer != QMessageBox::Yes) return;

    if (repo.deleteSemester(number))
        refresh();
    else
        QMessageBox::warning(this, "Delete Semester", "Semester not found.");
}