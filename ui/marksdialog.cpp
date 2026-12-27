#include "marksdialog.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>

static const char *names[7] = {"CT 1", "CT 2", "Mid", "Assignment",
                               "Attendance", "Final", "Total (direct)"};

MarksDialog::MarksDialog(Repository &repo, const student &s,
                         const std::vector<course> &courses, QWidget *parent)
    : QDialog(parent), repo(repo), current(s), courses(courses)
{
    setWindowTitle("Edit Marks");
    resize(420, 460);

    auto *form = new QFormLayout(this);

    courseBox = new QComboBox;
    for (const course &c : courses)
        courseBox->addItem(QString("Semester %1 - %2")
            .arg(c.semester).arg(QString::fromStdString(c.code)));
    form->addRow("Course:", courseBox);

    ruleBox = new QComboBox;
    ruleBox->addItems({"Average (15 each)", "Highest (15 each)",
                       "Sum (7.5 each)"});
    form->addRow("CT rule:", ruleBox);

    for (int i = 0; i < 7; i++) {
        fields[i] = new QLineEdit;
        fields[i]->setPlaceholderText("empty");
        form->addRow(QString(names[i]) + ":", fields[i]);
        connect(fields[i], &QLineEdit::textChanged, this,
                [this] { updateTotal(); });
    }

    // typing a part mark switches back from the direct total
    for (int i = 0; i < 6; i++)
        connect(fields[i], &QLineEdit::textEdited, this,
                [this] { fields[6]->clear(); });

    totalLabel = new QLabel;
    totalLabel->setObjectName("big");
    form->addRow("Total:", totalLabel);

    auto *saveButton = new QPushButton("Save");
    auto *closeButton = new QPushButton("Close");
    saveButton->setEnabled(!courses.empty());
    form->addRow(saveButton);
    form->addRow(closeButton);

    connect(saveButton, &QPushButton::clicked, this, [this] { save(); });
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(courseBox, &QComboBox::currentIndexChanged, this,
            [this] { showCourse(); });
    connect(ruleBox, &QComboBox::activated, this, [this] {
        fields[0]->clear();   // CT marks must be entered again
        fields[1]->clear();
        updateTotal();
    });

    showCourse();
}

void MarksDialog::showCourse()
{
    int index = courseBox->currentIndex();
    if (index < 0) return;

    const course &c = courses[index];
    Mark m = current.getMark(c.semester, c.code);

    ruleBox->setCurrentIndex(m.ctType >= 1 && m.ctType <= 3 ? m.ctType - 1 : 0);
    for (int i = 0; i < 7; i++)
        fields[i]->setText(m.v[i] < 0 ? QString() : QString::number(m.v[i]));
    updateTotal();
}

Mark MarksDialog::readForm(QString &error) const
{
    Mark m;
    m.ctType = ruleBox->currentIndex() + 1;
    float ctMax = m.ctType == 3 ? 7.5f : 15.0f;
    float limit[7] = {ctMax, ctMax, 30, 10, 5, 40, 100};

    for (int i = 0; i < 7; i++) {
        QString text = fields[i]->text().trimmed();
        if (text.isEmpty()) continue;

        bool ok = false;
        float x = text.toFloat(&ok);
        if (ok && x >= 0 && x <= limit[i])
            m.v[i] = x;
        else
            error = QString("%1 must be from 0 to %2.")
                        .arg(names[i]).arg(limit[i]);
    }
    return m;
}

void MarksDialog::updateTotal()
{
    QString error;
    Mark m = readForm(error);
    totalLabel->setText(error.isEmpty() ? QString::number(m.total()) : "-");
}

void MarksDialog::save()
{
    int index = courseBox->currentIndex();
    if (index < 0) return;

    QString error;
    Mark m = readForm(error);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Edit Marks", error);
        return;
    }

    m.semester = courses[index].semester;
    m.code = courses[index].code;
    
    if (repo.saveMark(current.id, m))
        accept();   // close and go back to the dashboard
    else
        QMessageBox::warning(this, "Edit Marks", "Could not save.");

    // if (repo.saveMark(current.id, m)) {
    //     current.getMark(m.semester, m.code) = m;
    //     QMessageBox::information(this, "Edit Marks", "Saved.");
    // } else {
    //     QMessageBox::warning(this, "Edit Marks", "Could not save.");
    // }
}