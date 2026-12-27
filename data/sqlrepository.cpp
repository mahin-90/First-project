#include "sqlrepository.h"
#include "filerepository.h"

#include <QCryptographicHash>
#include <QDir>
#include <QRandomGenerator>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>

static QString text(const std::string &s) { return QString::fromStdString(s); }

static QString makeSalt() {
    quint32 r[4];
    QRandomGenerator::system()->fillRange(r);
    return QByteArray(reinterpret_cast<const char *>(r), sizeof r).toHex();
}

static QString hashPassword(const std::string &password, const QString &salt) {
    const QByteArray s = salt.toUtf8();
    QByteArray data = QByteArray::fromStdString(password);
    for (int i = 0; i < 100000; i++)
        data = QCryptographicHash::hash(s + data, QCryptographicHash::Sha256);
    return data.toHex();
}

static QString setting(const QString &key) {
    QSqlQuery q;
    q.prepare("SELECT value FROM settings WHERE key = ?");
    q.addBindValue(key);
    return q.exec() && q.next() ? q.value(0).toString() : QString();
}

static bool saveSetting(const QString &key, const QString &value) {
    QSqlQuery q;
    q.prepare("INSERT OR REPLACE INTO settings VALUES (?, ?)");
    q.addBindValue(key);
    q.addBindValue(value);
    return q.exec();
}

SqlRepository::SqlRepository(const QString &databasePath) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(databasePath);
    if (!db.open()) return;

    const char *statements[] = {
        "PRAGMA foreign_keys = ON",
        "CREATE TABLE IF NOT EXISTS students ("
        " id INTEGER PRIMARY KEY, name TEXT NOT NULL,"
        " password_hash TEXT NOT NULL, salt TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS courses ("
        " id INTEGER PRIMARY KEY, semester INTEGER NOT NULL,"
        " code TEXT NOT NULL, name TEXT NOT NULL, teacher TEXT,"
        " credit REAL NOT NULL CHECK (credit > 0),"
        " UNIQUE (semester, code))",
        "CREATE TABLE IF NOT EXISTS marks ("
        " student_id INTEGER NOT NULL"
        "  REFERENCES students(id) ON DELETE CASCADE,"
        " course_id INTEGER NOT NULL"
        "  REFERENCES courses(id) ON DELETE CASCADE,"
        " ct_type INTEGER NOT NULL DEFAULT 0,"
        " ct1 REAL, ct2 REAL, mid REAL, assignment REAL,"
        " attendance REAL, final_exam REAL, direct_total REAL,"
        " PRIMARY KEY (student_id, course_id))",
        "CREATE TABLE IF NOT EXISTS settings ("
        " key TEXT PRIMARY KEY, value TEXT NOT NULL)"
    };

    QSqlQuery q;
    for (const char *sql : statements)
        if (!q.exec(sql)) return;
    ok = true;
}

bool SqlRepository::addStudent(int id, const std::string &name,
                               const std::string &password) {
    if (name.empty() || password.empty()) return false;

    const QString salt = makeSalt();
    QSqlQuery q;
    q.prepare("INSERT INTO students VALUES (?, ?, ?, ?)");
    q.addBindValue(id);
    q.addBindValue(text(name));
    q.addBindValue(hashPassword(password, salt));
    q.addBindValue(salt);
    return q.exec();   // fails if the ID is taken
}

bool SqlRepository::checkLogin(int id, const std::string &password) {
    QSqlQuery q;
    q.prepare("SELECT password_hash, salt FROM students WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec() || !q.next()) return false;
    return hashPassword(password, q.value(1).toString()) == q.value(0).toString();
}

bool SqlRepository::loadStudent(int id, student &out) {
    QSqlQuery q;
    q.prepare("SELECT name FROM students WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec() || !q.next()) return false;

    student s;
    s.id = id;
    s.name = q.value(0).toString().toStdString();

    q.prepare("SELECT c.semester, c.code, m.ct_type, m.ct1, m.ct2, m.mid,"
              " m.assignment, m.attendance, m.final_exam, m.direct_total"
              " FROM marks m JOIN courses c ON c.id = m.course_id"
              " WHERE m.student_id = ?");
    q.addBindValue(id);
    if (!q.exec()) return false;

    while (q.next()) {
        Mark m;
        m.semester = q.value(0).toInt();
        m.code = q.value(1).toString().toStdString();
        m.ctType = q.value(2).toInt();
        for (int i = 0; i < 7; i++)
            m.v[i] = q.isNull(i + 3) ? -1 : q.value(i + 3).toFloat();
        s.marks.push_back(m);
    }
    out = s;
    return true;
}

bool SqlRepository::deleteStudent(int id) {
    QSqlQuery q;
    q.prepare("DELETE FROM students WHERE id = ?");
    q.addBindValue(id);
    return q.exec() && q.numRowsAffected() > 0;
}

bool SqlRepository::saveMark(int studentId, const Mark &m) {
    QSqlQuery q;
    q.prepare("SELECT id FROM courses WHERE semester = ? AND code = ?");
    q.addBindValue(m.semester);
    q.addBindValue(text(m.code));
    if (!q.exec() || !q.next()) return false;
    const int courseId = q.value(0).toInt();

    q.prepare("INSERT OR REPLACE INTO marks VALUES (?,?,?,?,?,?,?,?,?,?)");
    q.addBindValue(studentId);
    q.addBindValue(courseId);
    q.addBindValue(m.ctType);
    for (float x : m.v)
        q.addBindValue(x < 0 ? QVariant() : QVariant(x));
    return q.exec();
}

bool SqlRepository::checkAdmin(const std::string &password) {
    const QString hash = setting("admin_hash");
    if (hash.isEmpty()) return password == "admin";   // first run
    return hashPassword(password, setting("admin_salt")) == hash;
}

bool SqlRepository::setAdminPassword(const std::string &password) {
    if (password.empty()) return false;
    const QString salt = makeSalt();
    return saveSetting("admin_salt", salt)
        && saveSetting("admin_hash", hashPassword(password, salt));
}

std::vector<course> SqlRepository::loadCourses() {
    std::vector<course> list;
    QSqlQuery q("SELECT semester, code, name, teacher, credit"
                " FROM courses ORDER BY semester, id");
    while (q.next()) {
        course c;
        c.semester = q.value(0).toInt();
        c.code = q.value(1).toString().toStdString();
        c.name = q.value(2).toString().toStdString();
        c.teacher = q.value(3).toString().toStdString();
        c.credit = q.value(4).toFloat();
        list.push_back(c);
    }
    return list;
}

bool SqlRepository::addCourse(const course &c) {
    if (c.code.empty() || c.credit <= 0) return false;

    QSqlQuery q;
    q.prepare("INSERT INTO courses (semester, code, name, teacher, credit)"
              " VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(c.semester);
    q.addBindValue(text(c.code));
    q.addBindValue(c.name.empty() ? QString("") : text(c.name));
    q.addBindValue(text(c.teacher));
    q.addBindValue(c.credit);
    return q.exec();
}

bool SqlRepository::deleteSemester(int semester) {
    QSqlQuery q;
    q.prepare("DELETE FROM courses WHERE semester = ?");
    q.addBindValue(semester);
    return q.exec() && q.numRowsAffected() > 0;
}

void SqlRepository::importTextFiles(const QString &folder) {
    if (setting("imported") == "yes") return;

    FileRepository files(folder.toStdString());
    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();

    for (const course &c : files.loadCourses())
        addCourse(c);

    for (const QString &fileName : QDir(folder).entryList({"*.txt"}, QDir::Files)) {
        bool isNumber = false;
        int id = fileName.chopped(4).toInt(&isNumber);
        student s;
        if (!isNumber || !files.loadStudent(id, s)) continue;

        if (addStudent(id, s.name, s.password))
            for (const Mark &m : s.marks)
                saveMark(id, m);
    }

    QFile admin(folder + "/admin.txt");
    if (admin.open(QIODevice::ReadOnly))
        setAdminPassword(admin.readLine().trimmed().toStdString());

    saveSetting("imported", "yes");
    if (!db.commit()) db.rollback();
}
bool SqlRepository::resetPassword(int id, const std::string &password) {
    if (password.empty()) return false;

    const QString salt = makeSalt();
    QSqlQuery q;
    q.prepare("UPDATE students SET password_hash = ?, salt = ? WHERE id = ?");
    q.addBindValue(hashPassword(password, salt));
    q.addBindValue(salt);
    q.addBindValue(id);
    return q.exec() && q.numRowsAffected() > 0;
}
std::vector<student> SqlRepository::loadUsers() {
    std::vector<student> list;
    QSqlQuery q("SELECT id, name FROM students ORDER BY id");
    while (q.next()) {
        student s;
        s.id = q.value(0).toInt();
        s.name = q.value(1).toString().toStdString();
        list.push_back(s);
    }
    return list;
}