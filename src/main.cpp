#include "repository/CSVHandler.h"
#include "views/LoginDialog.h"
#include "views/MainWindow.h"
#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QEventLoop>
#include <QMessageBox>
#include <exception>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    app.setApplicationName(QStringLiteral("Library Management"));
    app.setOrganizationName(QStringLiteral("Library"));
    QString dataDirectory = QDir::cleanPath(QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("../../data")));
    CSVHandler data(dataDirectory.toStdString());
    try
    {
        if (!data.loadAll())
        {
            QMessageBox::critical(nullptr,
                                  QStringLiteral("Lỗi dữ liệu"),
                                  QStringLiteral("Không thể đọc hoặc tạo các tệp CSV trong thư mục data."));
            return 1;
        }
    }
    catch (const std::exception &e)
    {
        QMessageBox::critical(nullptr,
                              QStringLiteral("Dữ liệu không hợp lệ"),
                              QString::fromUtf8(e.what()));
        return 1;
    }
    for (;;)
    {
        LoginDialog login(data);
        if (login.exec() != QDialog::Accepted)
            return 0;
        MainWindow window(data, login.userRole(), login.readerId());
        QEventLoop session;
        QObject::connect(&window, &MainWindow::logoutRequested, &window, [&window, &session]
                         {window.close();session.quit(); });
        QObject::connect(&app, &QGuiApplication::lastWindowClosed, &session, &QEventLoop::quit);
        window.show();
        session.exec();
    }
}
