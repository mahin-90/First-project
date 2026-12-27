#include <QApplication>
#include <QStandardPaths>

#include <QIcon>
#include <QDir>
#include <QMessageBox>
#include "data/sqlrepository.h"
// #include "data/filerepository.h"
#include "ui/dashboard.h"
#include "ui/loginwindow.h"
#include "ui/marksdialog.h"
#include "ui/theme.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("GPATracker");
    app.setDesktopFileName("gpatracker");
    app.setWindowIcon(QIcon(":/gpatracker.png"));
    app.setStyle("Fusion");
    app.setStyleSheet(darkTheme);

    QString folder = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);
    // FileRepository repo(folder.toStdString());
        QDir().mkpath(folder);
    SqlRepository repo(folder + "/gpatracker.db");
    if (!repo.isOpen()) {
        QMessageBox::critical(nullptr, "GPA Tracker",
                              "Could not open the database.");
        return 1;
    }
    //repo.importTextFiles(folder);

    while (true) {
        LoginWindow login(repo);
        if (login.exec() != QDialog::Accepted) return 0;

        while (true) {
            student s;
            if (!repo.loadStudent(login.studentId(), s)) return 0;
            std::vector<course> courses = repo.loadCourses();

            Dashboard dashboard(s, courses);
            int result = dashboard.exec();

            if (result == Dashboard::EditMarks) {
                MarksDialog marks(repo, s, courses);
                marks.exec();
            } else if (result == QDialog::Accepted) {
                break;      // signed out
            } else {
                return 0;   // window closed
            }
        }
    }
}