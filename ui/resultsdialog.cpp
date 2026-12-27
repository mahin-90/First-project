#include "resultsdialog.h"
#include "../core/gpa.h"

#include <QComboBox>
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>

ResultsDialog::ResultsDialog(const student &s,
                             const std::vector<course> &courses,
                             QWidget *parent)
    : QDialog(parent), current(s), courses(courses)
{
    setWindowTitle("Results");
    resize(900, 480);

    auto *layout = new QVBoxLayout(this);

    semesterBox = new QComboBox;
    semesterBox->addItem("All semesters", 0);
    int last = 0;
    for (const course &c : courses) {   // courses are sorted by semester
        if (c.semester == last) continue;
        last = c.semester;
        semesterBox->addItem(QString("Semester %1").arg(last), last);
    }
    layout->addWidget(semesterBox);

    table = new QTableWidget(0, 10);
    table->setHorizontalHeaderLabels(
        {"Sem", "Course", "CT 1", "CT 2", "Mid", "Assign.",
         "Attend.", "Final", "Total", "Grade"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    gpaLabel = new QLabel;
    gpaLabel->setObjectName("section");
    layout->addWidget(gpaLabel);

    connect(semesterBox, &QComboBox::currentIndexChanged, this,
            [this] { refresh(); });
    refresh();
}

void ResultsDialog::refresh()
{
    int selected = semesterBox->currentData().toInt();
    table->setRowCount(0);

    for (const course &c : courses) {
        if (selected != 0 && c.semester != selected) continue;

        Mark m;   // stays empty if no marks are saved
        for (const Mark &saved : current.marks)
            if (saved.semester == c.semester && saved.code == c.code)
                m = saved;

        QStringList cells = {QString::number(c.semester),
                             QString::fromStdString(c.code)};
        for (int i = 0; i < 6; i++)
            cells << (m.v[i] < 0 ? QString("-") : QString::number(m.v[i]));
        cells << QString::number(m.total());
        cells << (m.complete()
                  ? QString::number(gradePoint(m.total()), 'f', 2)
                  : QString("Incomplete"));

        int row = table->rowCount();
        table->insertRow(row);
        for (int col = 0; col < cells.size(); col++) {
            auto *item = new QTableWidgetItem(cells[col]);
            item->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, col, item);
        }
    }

    float passed = 0;
    float gpa = calcGpa(current, courses, selected, passed);
    gpaLabel->setText(QString("%1: %2     Completed credits: %3")
        .arg(selected == 0 ? "CGPA" : "SGPA")
        .arg(gpa < 0 ? QString("-") : QString::number(gpa, 'f', 2))
        .arg(passed));
}