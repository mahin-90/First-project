#include "dashboard.h"
#include "../core/gpa.h"
#include "../core/suggestion.h"
#include "resultsdialog.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>


static QLabel *makeLabel(const QString &text, const char *style)
{
    auto *label = new QLabel(text);
    label->setTextFormat(Qt::PlainText);
    label->setObjectName(style);
    return label;
}

static QFrame *makeCard(const QString &title, const QString &value)
{
    auto *card = new QFrame;
    card->setObjectName("card");
    auto *layout = new QVBoxLayout(card);
    layout->addWidget(makeLabel(title, "muted"));
    layout->addWidget(makeLabel(value, "big"));
    return card;
}

static QTableWidget *makeTable(const QStringList &headers, int rows)
{
    auto *table = new QTableWidget(rows, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    return table;
}

static void setCell(QTableWidget *table, int row, int col, const QString &text)
{
    auto *item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignCenter);
    table->setItem(row, col, item);
}

static QString needText(float target, float total, float best)
{
    if (total >= target) return "Done";
    if (best < target) return "Not possible";
    return QString::number(target - total, 'g', 4);
}

Dashboard::Dashboard(const student &s, const std::vector<course> &courses,
                     QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("GPA Tracker");
    setWindowFlag(Qt::Window);   // allow maximize
    resize(760, 620);

    float passed = 0;
    float cgpa = calcGpa(s, courses, 0, passed);
    Suggestion sug = makeSuggestion(s, courses);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(14);

    // Header
    auto *header = new QHBoxLayout;
    auto *who = new QVBoxLayout;
    who->addWidget(makeLabel(QString::fromStdString(s.name), "title"));
    who->addWidget(makeLabel("ID: " + QString::number(s.id), "muted"));
    auto *signOut = new QPushButton("Sign Out");
    header->addLayout(who);
    header->addStretch();
    
    auto *results = new QPushButton("Results");
    header->addWidget(results);
    connect(results, &QPushButton::clicked, this, [this, s, courses] {
    ResultsDialog dialog(s, courses, this);
    dialog.exec();
    });

    auto *edit = new QPushButton("Edit Marks");
    header->addWidget(edit);
    connect(edit, &QPushButton::clicked, this, [this] { done(EditMarks); });
    header->addWidget(signOut);
    layout->addLayout(header);
    connect(signOut, &QPushButton::clicked, this, &QDialog::accept);

    // Summary cards
    auto *cards = new QHBoxLayout;
    cards->addWidget(makeCard("Current CGPA",
        cgpa < 0 ? QString("-") : QString::number(cgpa, 'f', 2)));
    cards->addWidget(makeCard("Completed Credits",
        QString::number(passed)));
    cards->addWidget(makeCard("Running Semester",
        sug.semester == 0 ? QString("-") : QString::number(sug.semester)));
    layout->addLayout(cards);

    // Current semester
    layout->addWidget(makeLabel("This semester", "section"));
    auto *progress = makeTable({"Course", "Marks", "Need for A+", "Need to pass"},
                               int(sug.progress.size()));
    for (int i = 0; i < int(sug.progress.size()); i++) {
        const CourseProgress &p = sug.progress[i];
        setCell(progress, i, 0, QString::fromStdString(p.code));
        setCell(progress, i, 1, QString::number(p.total, 'g', 4));
        setCell(progress, i, 2, needText(80, p.total, p.best));
        setCell(progress, i, 3, needText(40, p.total, p.best));
    }
    layout->addWidget(progress);

    // Suggestions
    layout->addWidget(makeLabel("Suggestions", "section"));
    if (sug.advice.empty()) {
        layout->addWidget(makeLabel("Nothing to suggest yet.", "muted"));
    } else {
        auto *advice = makeTable({"Course", "Action", "CGPA gain"},
                                 int(sug.advice.size()));
        for (int i = 0; i < int(sug.advice.size()); i++) {
            const Advice &a = sug.advice[i];
            setCell(advice, i, 0, QString::fromStdString(a.code));
            setCell(advice, i, 1, a.retake ? "Retake" : "Improve");
            setCell(advice, i, 2, "+" + QString::number(a.gain, 'f', 2));
        }
        layout->addWidget(advice);
    }
}