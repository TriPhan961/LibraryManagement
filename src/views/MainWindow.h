#pragma once
#include <QMainWindow>
#include <string>
#include "../repository/CSVHandler.h"

class QLabel;
class QDate;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QTableWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
    CSVHandler &data;
    bool librarian;
    std::string readerId;
    QStackedWidget *pages;
    QTableWidget *booksTable;
    QTableWidget *readersTable;
    QTableWidget *borrowsTable;
    QLineEdit *search;
    QLabel *welcomeLabel;
    QLabel *totalBooksValue;
    QLabel *availableValue;
    QLabel *activeLoansValue;
    QLabel *overdueValue;
    QLabel *statusText;
    void buildInterface();
    void refresh();
    void showPage(int index);
    std::string selectedId(QTableWidget *table) const;
    void addBook();
    void editBook();
    void disableBook();
    void addReader();
    void editReader();
    void disableReader();
    void returnBook();
    void updateSelectedDueDate(const QDate &date);
    void updateAllDueDates(const QDate &date);

public:
    MainWindow(CSVHandler &data, const std::string &role, const std::string &readerId, QWidget *parent = nullptr);
signals:
    void logoutRequested();
};
