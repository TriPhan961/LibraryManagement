#pragma once
#include <QDialog>
#include <string>
#include "../controllers/AuthController.h"

class QLineEdit;

class LoginDialog : public QDialog
{
    QLineEdit *username;
    QLineEdit *password;
    AuthController auth;
    std::string roleValue;
    std::string readerValue;
    void submit();

public:
    explicit LoginDialog(CSVHandler &data, QWidget *parent = nullptr);
    const std::string &userRole() const { return roleValue; }
    const std::string &readerId() const { return readerValue; }
};
