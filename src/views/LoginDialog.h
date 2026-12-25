#pragma once
#include <QDialog>
#include <string>
#include "../controllers/AuthController.h"

class QLineEdit;
class QComboBox;

class LoginDialog : public QDialog {
    QLineEdit* username;
    QLineEdit* password;
    QComboBox* role;
    AuthController auth;
    std::string roleValue;
    std::string readerValue;
    void submit();
public:
    explicit LoginDialog(CSVHandler& data, QWidget* parent=nullptr);
    const std::string& userRole() const { return roleValue; }
    const std::string& readerId() const { return readerValue; }
};
