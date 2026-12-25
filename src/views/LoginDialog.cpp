#include "LoginDialog.h"
#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(CSVHandler& data, QWidget* parent) : QDialog(parent), auth(data) {
    setWindowTitle(QStringLiteral("Đăng nhập | Thư viện"));
    setModal(true);
    setFixedWidth(440);
    setStyleSheet(QStringLiteral(
        "QDialog{background:#f4f7fb;} QLabel{color:#27364b;}"
        "QLineEdit,QComboBox{background:white;border:1px solid #d7e0eb;border-radius:9px;padding:11px;color:#17253a;}"
        "QLineEdit:focus,QComboBox:focus{border:1px solid #4776e6;}"
        "QPushButton#loginButton{background:#315fce;color:white;border:0;border-radius:9px;padding:12px;font-weight:700;}"
        "QPushButton#loginButton:hover{background:#244fb8;}"));

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(30, 28, 30, 28);
    root->setSpacing(14);
    auto* mark = new QLabel(QStringLiteral("▣  LIBRARY"));
    mark->setStyleSheet(QStringLiteral("color:#315fce;font-size:14px;font-weight:800;letter-spacing:2px;"));
    auto* title = new QLabel(QStringLiteral("Chào mừng trở lại"));
    title->setStyleSheet(QStringLiteral("color:#17253a;font-size:25px;font-weight:750;"));
    auto* subtitle = new QLabel(QStringLiteral("Đăng nhập để tiếp tục quản lý thư viện"));
    subtitle->setStyleSheet(QStringLiteral("color:#748198;font-size:13px;"));
    root->addWidget(mark);
    root->addWidget(title);
    root->addWidget(subtitle);

    auto* form = new QFormLayout;
    form->setVerticalSpacing(10);
    form->setLabelAlignment(Qt::AlignLeft);
    username = new QLineEdit;
    username->setPlaceholderText(QStringLiteral("Nhập tên tài khoản hoặc mã độc giả"));
    password = new QLineEdit;
    password->setEchoMode(QLineEdit::Password);
    password->setPlaceholderText(QStringLiteral("Nhập mật khẩu"));
    role = new QComboBox;
    role->addItem(QStringLiteral("Thủ thư"), QStringLiteral("LIBRARIAN"));
    role->addItem(QStringLiteral("Độc giả"), QStringLiteral("READER"));
    form->addRow(QStringLiteral("Tài khoản"), username);
    form->addRow(QStringLiteral("Mật khẩu"), password);
    form->addRow(QStringLiteral("Vai trò"), role);
    root->addLayout(form);

    auto* loginButton = new QPushButton(QStringLiteral("Đăng nhập"));
    loginButton->setObjectName(QStringLiteral("loginButton"));
    root->addWidget(loginButton);
    auto* hint = new QLabel(QStringLiteral("Mặc định: admin / admin123"));
    hint->setStyleSheet(QStringLiteral("color:#8793a6;font-size:12px;"));
    root->addWidget(hint, 0, Qt::AlignHCenter);
    connect(loginButton, &QPushButton::clicked, this, [this]{ submit(); });
    connect(password, &QLineEdit::returnPressed, this, [this]{ submit(); });
    username->setFocus();
}

void LoginDialog::submit() {
    std::string authenticatedRole, readerId;
    if (!auth.login(username->text().toUtf8().toStdString(), password->text().toUtf8().toStdString(), authenticatedRole, readerId)
        || authenticatedRole != role->currentData().toString().toStdString()) {
        password->clear();
        password->setPlaceholderText(QStringLiteral("Sai thông tin đăng nhập"));
        password->setStyleSheet(QStringLiteral("border:1px solid #e45c67;"));
        return;
    }
    roleValue = authenticatedRole;
    readerValue = readerId;
    accept();
}
