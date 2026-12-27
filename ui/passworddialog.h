#ifndef PASSWORDDIALOG_H
#define PASSWORDDIALOG_H

#include "../data/repository.h"

class QWidget;

// forgot = true asks for the master key instead of the current password
void changeAdminPassword(Repository &repo, bool forgot, QWidget *parent);

#endif