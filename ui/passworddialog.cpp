#include "passworddialog.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>

static const char *masterKey = "mahin";

void changeAdminPassword(Repository &repo, bool forgot, QWidget *parent)
{
    QDialog dialog(parent);
    dialog.setWindowTitle(forgot ? "Reset Password" : "Change Password");
    dialog.resize(360, 180);

    auto *form = new QFormLayout(&dialog);
    auto *oldField = new QLineEdit;
    auto *newField = new QLineEdit;
    auto *againField = new QLineEdit;
    for (QLineEdit *field : {oldField, newField, againField})
        field->setEchoMode(QLineEdit::Password);

    form->addRow(forgot ? "Master key:" : "Current password:", oldField);
    form->addRow("New password:", newField);
    form->addRow("Repeat new:", againField);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected,
                     &dialog, &QDialog::reject);

    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
        std::string old = oldField->text().toStdString();
        bool allowed = forgot ? old == masterKey : repo.checkAdmin(old);
        QString error;

        if (!allowed)
            error = forgot ? "Wrong master key." : "Wrong current password.";
        else if (newField->text() != againField->text())
            error = "The new passwords don't match.";
        else if (!repo.setAdminPassword(newField->text().toStdString()))
            error = "Could not save. The password can't be empty.";

        if (error.isEmpty())
            dialog.accept();
        else
            QMessageBox::warning(&dialog, dialog.windowTitle(), error);
    });

    dialog.exec();
}