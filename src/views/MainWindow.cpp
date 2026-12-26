#include "MainWindow.h"
#include "../controllers/BookController.h"
#include "../controllers/ReaderController.h"
#include "../controllers/BorrowController.h"
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

static QString qstr(const std::string &value) { return QString::fromUtf8(value.c_str(), static_cast<int>(value.size())); }
static std::string stdstr(const QString &value) { return value.toUtf8().toStdString(); }
static QTableWidget *makeTable(const QStringList &headers)
{
    auto *table = new QTableWidget;
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setShowGrid(false);
    table->setMinimumHeight(360);
    return table;
}
static void putRow(QTableWidget *table, int row, const QStringList &values)
{
    table->insertRow(row);
    for (int col = 0; col < values.size(); ++col)
    {
        auto *item = new QTableWidgetItem(values[col]);
        if (col == 0)
            item->setData(Qt::UserRole, values[0]);
        table->setItem(row, col, item);
    }
}
static bool collectForm(QWidget *parent, const QString &title, const QStringList &labels,
                        const QStringList &initial, QStringList &values, bool passwordLast = false)
{
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setMinimumWidth(420);
    QFormLayout form(&dialog);
    QLineEdit *fields[5]{};
    for (int i = 0; i < labels.size() && i < 5; ++i)
    {
        fields[i] = new QLineEdit;
        if (passwordLast && i == labels.size() - 1)
            fields[i]->setEchoMode(QLineEdit::Password);
        if (i < initial.size())
            fields[i]->setText(initial[i]);
        form.addRow(labels[i], fields[i]);
    }
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Lưu"));
    buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Hủy"));
    form.addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return false;
    for (int i = 0; i < labels.size() && i < 5; ++i)
        values << fields[i]->text().trimmed();
    return true;
}

MainWindow::MainWindow(CSVHandler &source, const std::string &role, const std::string &id, QWidget *parent)
    : QMainWindow(parent), data(source), librarian(role == "LIBRARIAN"), readerId(id)
{
    buildInterface();
    refresh();
}

void MainWindow::buildInterface()
{
    setWindowTitle(QStringLiteral("Library | Quản lý thư viện"));
    resize(1240, 790);
    setMinimumSize(980, 650);
    setStyleSheet(QStringLiteral(
        "QMainWindow{background:#f3f6fb;} QWidget#sidebar{background:#14243b;}"
        "QLabel#brand{color:#ffffff;font-size:20px;font-weight:800;padding:8px 4px 22px;}"
        "QLabel#sideCaption{color:#8495ad;font-size:10px;font-weight:700;letter-spacing:2px;padding:12px 10px 4px;}"
        "QPushButton#navButton{color:#b8c5d8;background:transparent;border:0;border-radius:9px;text-align:left;padding:12px 14px;font-size:14px;}"
        "QPushButton#navButton:hover{background:#203653;color:white;}"
        "QPushButton#navButton:checked{background:#315fce;color:white;font-weight:700;}"
        "QWidget#content{background:#f3f6fb;} QLabel#pageTitle{font-size:24px;font-weight:750;color:#18283f;}"
        "QLabel#muted{color:#77869b;font-size:13px;} QWidget#panel{background:white;border:1px solid #e6ebf2;border-radius:13px;}"
        "QLabel#cardTitle{color:#738198;font-size:12px;font-weight:600;} QLabel#cardValue{color:#17283f;font-size:27px;font-weight:750;}"
        "QPushButton#primary{background:#315fce;color:white;border:0;border-radius:8px;padding:10px 15px;font-weight:700;}"
        "QPushButton#primary:hover{background:#254eae;} QPushButton#secondary{background:white;color:#35465e;border:1px solid #dce4ee;border-radius:8px;padding:9px 14px;font-weight:600;}"
        "QPushButton#secondary:hover{background:#f4f7fb;} QLineEdit{background:white;border:1px solid #dce4ee;border-radius:8px;padding:10px 12px;color:#1d2b40;}"
        "QLineEdit:focus{border:1px solid #4776e6;} QTableWidget{background:white;alternate-background-color:#f8fafd;border:0;border-radius:10px;color:#27364b;selection-background-color:#e6efff;selection-color:#173d91;}"
        "QHeaderView::section{background:#f3f6fa;color:#68788f;border:0;padding:11px;font-weight:700;}"
        "QStatusBar{background:white;color:#748198;border-top:1px solid #e7ecf2;}"));

    auto *central = new QWidget;
    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    auto *sidebar = new QWidget;
    sidebar->setObjectName(QStringLiteral("sidebar"));
    sidebar->setFixedWidth(224);
    auto *side = new QVBoxLayout(sidebar);
    side->setContentsMargins(16, 20, 16, 16);
    side->setSpacing(7);
    auto *brand = new QLabel(QStringLiteral("▣  LIBRARY"));
    brand->setObjectName(QStringLiteral("brand"));
    side->addWidget(brand);
    auto *caption = new QLabel(QStringLiteral("KHÔNG GIAN LÀM VIỆC"));
    caption->setObjectName(QStringLiteral("sideCaption"));
    side->addWidget(caption);
    pages = new QStackedWidget;
    const QStringList adminNames{QStringLiteral("Tổng quan"), QStringLiteral("Sách"), QStringLiteral("Độc giả"), QStringLiteral("Mượn / Trả"), QStringLiteral("Thống kê")};
    const QStringList readerNames{QStringLiteral("Tổng quan"), QStringLiteral("Tra cứu sách"), QStringLiteral("Sách đang mượn")};
    const QStringList names = librarian ? adminNames : readerNames;
    for (int i = 0; i < names.size(); ++i)
    {
        auto *button = new QPushButton(QStringLiteral("  ") + names[i]);
        button->setObjectName(QStringLiteral("navButton"));
        button->setCheckable(true);
        side->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, i]
                { showPage(i); });
    }
    side->addStretch();
    auto *roleLabel = new QLabel(librarian ? QStringLiteral("●  Thủ thư") : QStringLiteral("●  Độc giả: ") + qstr(readerId));
    roleLabel->setStyleSheet(QStringLiteral("color:#a9b8cc;padding:10px 8px;"));
    side->addWidget(roleLabel);
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("content"));
    auto *cv = new QVBoxLayout(content);
    cv->setContentsMargins(28, 20, 28, 20);
    cv->setSpacing(16);
    auto *top = new QHBoxLayout;
    auto *appTitle = new QLabel(QStringLiteral("THƯ VIỆN SỐ"));
    appTitle->setStyleSheet(QStringLiteral("color:#315fce;font-weight:800;letter-spacing:2px;"));
    top->addWidget(appTitle);
    top->addStretch();
    auto *roleTop = new QLabel(librarian ? QStringLiteral("Thủ thư  ·  admin") : QStringLiteral("Độc giả  ·  ") + qstr(readerId));
    roleTop->setStyleSheet(QStringLiteral("color:#66758b;background:white;border:1px solid #e6ebf2;border-radius:16px;padding:7px 12px;"));
    top->addWidget(roleTop);
    auto *logout = new QPushButton(QStringLiteral("Đăng xuất"));
    logout->setObjectName(QStringLiteral("secondary"));
    top->addWidget(logout);
    connect(logout, &QPushButton::clicked, this, [this]
            { emit logoutRequested(); });
    cv->addLayout(top);

    auto *dashboard = new QWidget;
    auto *dv = new QVBoxLayout(dashboard);
    dv->setContentsMargins(0, 0, 0, 0);
    auto *welcome = new QWidget;
    auto *wv = new QVBoxLayout(welcome);
    wv->setContentsMargins(0, 4, 0, 6);
    welcomeLabel = new QLabel(librarian ? QStringLiteral("Xin chào, Thủ thư") : QStringLiteral("Xin chào, ") + qstr(readerId));
    welcomeLabel->setObjectName(QStringLiteral("pageTitle"));
    auto *sub = new QLabel(QStringLiteral("Theo dõi hoạt động thư viện của bạn trong hôm nay."));
    sub->setObjectName(QStringLiteral("muted"));
    wv->addWidget(welcomeLabel);
    wv->addWidget(sub);
    dv->addWidget(welcome);
    auto *cards = new QHBoxLayout;
    cards->setSpacing(14);
    auto makeCard = [&](const QString &title, QLabel *&value)
    {auto* panel=new QWidget;panel->setObjectName(QStringLiteral("panel"));auto* v=new QVBoxLayout(panel);v->setContentsMargins(18,16,18,16);auto* t=new QLabel(title);t->setObjectName(QStringLiteral("cardTitle"));value=new QLabel("0");value->setObjectName(QStringLiteral("cardValue"));v->addWidget(t);v->addWidget(value);cards->addWidget(panel); };
    makeCard(QStringLiteral("ĐẦU SÁCH ĐANG HOẠT ĐỘNG"), totalBooksValue);
    makeCard(QStringLiteral("BẢN SÁCH CÓ SẴN"), availableValue);
    makeCard(QStringLiteral("PHIẾU ĐANG MƯỢN"), activeLoansValue);
    makeCard(QStringLiteral("PHIẾU QUÁ HẠN"), overdueValue);
    dv->addLayout(cards);
    auto *quickPanel = new QWidget;
    quickPanel->setObjectName(QStringLiteral("panel"));
    auto *qv = new QVBoxLayout(quickPanel);
    qv->setContentsMargins(20, 18, 20, 18);
    auto *quickTitle = new QLabel(QStringLiteral("Bắt đầu nhanh"));
    quickTitle->setStyleSheet(QStringLiteral("font-size:16px;font-weight:700;color:#1d2c42;"));
    qv->addWidget(quickTitle);
    auto *quickDesc = new QLabel(librarian ? QStringLiteral("Mở danh mục sách để tra cứu, cập nhật kho hoặc lập phiếu mượn.") : QStringLiteral("Tra cứu danh mục hoặc xem các phiếu mượn gắn với tài khoản của bạn."));
    quickDesc->setObjectName(QStringLiteral("muted"));
    qv->addWidget(quickDesc);
    auto *quickButton = new QPushButton(librarian ? QStringLiteral("Mở quản lý sách  →") : QStringLiteral("Tra cứu sách  →"));
    quickButton->setObjectName(QStringLiteral("primary"));
    quickButton->setMaximumWidth(210);
    qv->addWidget(quickButton, 0, Qt::AlignLeft);
    connect(quickButton, &QPushButton::clicked, this, [this]
            { showPage(1); });
    dv->addWidget(quickPanel);
    dv->addStretch();
    pages->addWidget(dashboard);

    auto *bookPage = new QWidget;
    auto *bv = new QVBoxLayout(bookPage);
    bv->setContentsMargins(0, 0, 0, 0);
    auto *bookHeading = new QLabel(librarian ? QStringLiteral("Quản lý sách") : QStringLiteral("Tra cứu sách"));
    bookHeading->setObjectName(QStringLiteral("pageTitle"));
    bv->addWidget(bookHeading);
    auto *bookTools = new QHBoxLayout;
    search = new QLineEdit;
    search->setPlaceholderText(QStringLiteral("Tìm theo tên sách, tác giả hoặc thể loại..."));
    bookTools->addWidget(search, 1);
    if (librarian)
    {
        auto *add = new QPushButton(QStringLiteral("＋  Thêm sách"));
        add->setObjectName(QStringLiteral("primary"));
        bookTools->addWidget(add);
        connect(add, &QPushButton::clicked, this, [this]
                { addBook(); });
    }
    bv->addLayout(bookTools);
    booksTable = makeTable({QStringLiteral("MÃ SÁCH"), QStringLiteral("TÊN SÁCH"), QStringLiteral("TÁC GIẢ"), QStringLiteral("THỂ LOẠI"), QStringLiteral("NHÀ XUẤT BẢN"), QStringLiteral("TỔNG"), QStringLiteral("CÒN"), QStringLiteral("TRẠNG THÁI")});
    bv->addWidget(booksTable);
    connect(search, &QLineEdit::textChanged, this, [this]
            { refresh(); });
    if (librarian)
    {
        auto *actions = new QHBoxLayout;
        actions->addStretch();
        auto *edit = new QPushButton(QStringLiteral("Sửa sách"));
        edit->setObjectName(QStringLiteral("secondary"));
        auto *disable = new QPushButton(QStringLiteral("Ngừng lưu hành"));
        disable->setObjectName(QStringLiteral("secondary"));
        actions->addWidget(edit);
        actions->addWidget(disable);
        bv->addLayout(actions);
        connect(edit, &QPushButton::clicked, this, [this]
                { editBook(); });
        connect(disable, &QPushButton::clicked, this, [this]
                { disableBook(); });
    }
    pages->addWidget(bookPage);

    if (librarian)
    {
        auto *readerPage = new QWidget;
        auto *rv = new QVBoxLayout(readerPage);
        rv->setContentsMargins(0, 0, 0, 0);
        auto *h = new QHBoxLayout;
        auto *title = new QLabel(QStringLiteral("Quản lý độc giả"));
        title->setObjectName(QStringLiteral("pageTitle"));
        h->addWidget(title);
        h->addStretch();
        auto *add = new QPushButton(QStringLiteral("＋  Thêm độc giả"));
        add->setObjectName(QStringLiteral("primary"));
        h->addWidget(add);
        rv->addLayout(h);
        readersTable = makeTable({QStringLiteral("MÃ ĐỘC GIẢ"), QStringLiteral("HỌ VÀ TÊN"), QStringLiteral("SỐ ĐIỆN THOẠI"), QStringLiteral("EMAIL"), QStringLiteral("USERNAME"), QStringLiteral("TRẠNG THÁI")});
        rv->addWidget(readersTable);
        auto *acts = new QHBoxLayout;
        acts->addStretch();
        auto *edit = new QPushButton(QStringLiteral("Sửa thông tin"));
        edit->setObjectName(QStringLiteral("secondary"));
        auto *lock = new QPushButton(QStringLiteral("Khóa độc giả"));
        lock->setObjectName(QStringLiteral("secondary"));
        acts->addWidget(edit);
        acts->addWidget(lock);
        rv->addLayout(acts);
        connect(add, &QPushButton::clicked, this, [this]
                { addReader(); });
        connect(edit, &QPushButton::clicked, this, [this]
                { editReader(); });
        connect(lock, &QPushButton::clicked, this, [this]
                { disableReader(); });
        pages->addWidget(readerPage);
    }

    auto *loanPage = new QWidget;
    auto *lv = new QVBoxLayout(loanPage);
    lv->setContentsMargins(0, 0, 0, 0);
    auto *loanTitle = new QLabel(librarian ? QStringLiteral("Mượn và trả sách") : QStringLiteral("Sách đang mượn"));
    loanTitle->setObjectName(QStringLiteral("pageTitle"));
    lv->addWidget(loanTitle);
    if (librarian)
    {
        auto *panel = new QWidget;
        panel->setObjectName(QStringLiteral("panel"));
        auto *form = new QHBoxLayout(panel);
        form->setContentsMargins(14, 12, 14, 12);
        auto *readerInput = new QLineEdit;
        readerInput->setObjectName(QStringLiteral("borrowReader"));
        readerInput->setPlaceholderText(QStringLiteral("Mã độc giả, ví dụ RD001"));
        auto *bookInput = new QLineEdit;
        bookInput->setObjectName(QStringLiteral("borrowBook"));
        bookInput->setPlaceholderText(QStringLiteral("Mã sách, ví dụ BK001"));
        auto *dueInput = new QDateEdit(QDate::currentDate().addDays(14));
        dueInput->setObjectName(QStringLiteral("borrowDueDate"));
        dueInput->setCalendarPopup(true);
        dueInput->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
        auto *issue = new QPushButton(QStringLiteral("Lập phiếu mượn"));
        issue->setObjectName(QStringLiteral("primary"));
        form->addWidget(readerInput);
        form->addWidget(bookInput);
        form->addWidget(dueInput);
        form->addWidget(issue);
        lv->addWidget(panel);
        connect(issue, &QPushButton::clicked, this, [this, readerInput, bookInput, dueInput]
                {BorrowController c(data,true);std::string error;if(!c.borrow(stdstr(readerInput->text().trimmed()),stdstr(bookInput->text().trimmed()),stdstr(dueInput->date().toString(Qt::ISODate)),error))QMessageBox::warning(this,QStringLiteral("Không thể mượn"),qstr(error));else statusText->setText(QStringLiteral("Đã tạo phiếu mượn thành công."));readerInput->clear();bookInput->clear();refresh(); });
    }
    borrowsTable = makeTable({QStringLiteral("MÃ PHIẾU"), QStringLiteral("MÃ ĐỘC GIẢ"), QStringLiteral("MÃ SÁCH"), QStringLiteral("NGÀY MƯỢN"), QStringLiteral("HẠN TRẢ"), QStringLiteral("NGÀY TRẢ"), QStringLiteral("TRẠNG THÁI")});
    lv->addWidget(borrowsTable);
    if (librarian)
    {
        auto *actions = new QHBoxLayout;
        auto *dueInput = new QDateEdit(QDate::currentDate().addDays(14));
        dueInput->setObjectName(QStringLiteral("changeDueDate"));
        dueInput->setCalendarPopup(true);
        dueInput->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
        auto *allDue = new QPushButton(QStringLiteral("Áp dụng hạn cho toàn bộ phiếu đang mượn"));
        allDue->setObjectName(QStringLiteral("secondary"));
        auto *oneDue = new QPushButton(QStringLiteral("Đổi hạn phiếu đã chọn"));
        oneDue->setObjectName(QStringLiteral("secondary"));
        auto *giveBack = new QPushButton(QStringLiteral("Ghi nhận trả sách"));
        giveBack->setObjectName(QStringLiteral("secondary"));
        actions->addWidget(dueInput);
        actions->addWidget(allDue);
        actions->addWidget(oneDue);
        actions->addWidget(giveBack);
        lv->addLayout(actions);
        connect(allDue, &QPushButton::clicked, this, [this, dueInput]
                { updateAllDueDates(dueInput->date()); });
        connect(oneDue, &QPushButton::clicked, this, [this, dueInput]
                { updateSelectedDueDate(dueInput->date()); });
        connect(giveBack, &QPushButton::clicked, this, [this]
                { returnBook(); });
    }
    pages->addWidget(loanPage);
    if (librarian)
    {
        auto *report = new QWidget;
        auto *reportLayout = new QVBoxLayout(report);
        reportLayout->setContentsMargins(0, 0, 0, 0);
        auto *title = new QLabel(QStringLiteral("Thống kê thư viện"));
        title->setObjectName(QStringLiteral("pageTitle"));
        reportLayout->addWidget(title);
        auto *info = new QLabel(QStringLiteral("Số liệu được cập nhật tự động sau mỗi thao tác."));
        info->setObjectName(QStringLiteral("muted"));
        reportLayout->addWidget(info);
        auto *reportTable = makeTable({QStringLiteral("CHỈ SỐ"), QStringLiteral("GIÁ TRỊ")});
        reportTable->setObjectName(QStringLiteral("reportTable"));
        reportLayout->addWidget(reportTable);
        pages->addWidget(report);
    }
    auto *body = new QHBoxLayout;
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(0);
    body->addWidget(sidebar);
    body->addWidget(content, 1);
    cv->addWidget(pages, 1);
    root->addLayout(body);
    setCentralWidget(central);
    statusText = new QLabel(QStringLiteral("Sẵn sàng"));
    statusBar()->addWidget(statusText, 1);
    showPage(0);
}

void MainWindow::showPage(int index)
{
    pages->setCurrentIndex(index);
    auto buttons = findChildren<QPushButton *>(QStringLiteral("navButton"));
    for (int i = 0; i < buttons.size(); ++i)
        buttons[i]->setChecked(i == index);
    refresh();
}
std::string MainWindow::selectedId(QTableWidget *table) const
{
    int row = table->currentRow();
    return row < 0 || !table->item(row, 0) ? std::string() : stdstr(table->item(row, 0)->text());
}

void MainWindow::refresh()
{
    QString query = search ? search->text().trimmed() : QString();
    booksTable->setRowCount(0);
    int activeBooks = 0, available = 0;
    for (int i = 0; i < data.books.size(); ++i)
    {
        const Book &b = data.books.at(i);
        if (b.status != "ACTIVE")
            continue;
        ++activeBooks;
        available += b.availableQty;
        QString title = qstr(b.title), author = qstr(b.author), category = qstr(b.category);
        if (!query.isEmpty() && !title.contains(query, Qt::CaseInsensitive) && !author.contains(query, Qt::CaseInsensitive) && !category.contains(query, Qt::CaseInsensitive))
            continue;
        putRow(booksTable, booksTable->rowCount(), {qstr(b.id), title, author, category, qstr(b.publisher), QString::number(b.totalQty), QString::number(b.availableQty), QStringLiteral("Đang lưu hành")});
    }
    if (librarian)
    {
        readersTable->setRowCount(0);
        for (int i = 0; i < data.readers.size(); ++i)
        {
            const Reader &r = data.readers.at(i);
            std::string username;
            for (int j = 0; j < data.accounts.size(); ++j)
                if (data.accounts.at(j).readerId == r.id)
                {
                    username = data.accounts.at(j).username;
                    break;
                }
            putRow(readersTable, readersTable->rowCount(), {qstr(r.id), qstr(r.fullName), qstr(r.phone), qstr(r.email), qstr(username), r.status == "ACTIVE" ? QStringLiteral("Hoạt động") : QStringLiteral("Đã khóa")});
        }
    }
    int activeLoans = 0, overdue = 0;
    borrowsTable->setRowCount(0);
    QDate today = QDate::currentDate();
    for (int i = 0; i < data.borrows.size(); ++i)
    {
        const BorrowRecord &b = data.borrows.at(i);
        bool late = b.status != "RETURNED" && QDate::fromString(qstr(b.dueDate), Qt::ISODate) < today;
        if (b.status != "RETURNED")
        {
            ++activeLoans;
            if (late)
                ++overdue;
        }
        if (!librarian && b.readerId != readerId)
            continue;
        QString state = b.status == "RETURNED" ? QStringLiteral("Đã trả") : (late ? QStringLiteral("Quá hạn") : QStringLiteral("Đang mượn"));
        putRow(borrowsTable, borrowsTable->rowCount(), {qstr(b.id), qstr(b.readerId), qstr(b.bookId), qstr(b.borrowDate), qstr(b.dueDate), qstr(b.returnDate), state});
    }
    totalBooksValue->setText(QString::number(activeBooks));
    availableValue->setText(QString::number(available));
    activeLoansValue->setText(QString::number(activeLoans));
    overdueValue->setText(QString::number(overdue));
    if (auto *report = findChild<QTableWidget *>(QStringLiteral("reportTable")))
    {
        report->setRowCount(0);
        putRow(report, 0, {QStringLiteral("Đầu sách đang hoạt động"), QString::number(activeBooks)});
        putRow(report, 1, {QStringLiteral("Bản sách có sẵn"), QString::number(available)});
        putRow(report, 2, {QStringLiteral("Phiếu đang mượn"), QString::number(activeLoans)});
        putRow(report, 3, {QStringLiteral("Phiếu quá hạn"), QString::number(overdue)});
    }
}

void MainWindow::addBook()
{
    QStringList v;
    if (!collectForm(this, QStringLiteral("Thêm sách"), {QStringLiteral("Tên sách"), QStringLiteral("Tác giả"), QStringLiteral("Thể loại"), QStringLiteral("Nhà xuất bản"), QStringLiteral("Tổng số bản")}, {}, v))
        return;
    bool ok = false;
    int qty = v[4].toInt(&ok);
    BookController c(data, librarian);
    std::string error;
    if (!ok || !c.add(stdstr(v[0]), stdstr(v[1]), stdstr(v[2]), stdstr(v[3]), qty, error))
        QMessageBox::warning(this, QStringLiteral("Không thể thêm sách"), error.empty() ? QStringLiteral("Số lượng phải là số nguyên dương.") : qstr(error));
    else
        statusText->setText(QStringLiteral("Đã thêm sách mới."));
    refresh();
}
void MainWindow::editBook()
{
    std::string id = selectedId(booksTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn sách"), QStringLiteral("Hãy chọn một dòng sách cần sửa."));
        return;
    }
    for (int i = 0; i < data.books.size(); ++i)
        if (data.books.at(i).id == id)
        {
            const Book &b = data.books.at(i);
            QStringList initial{qstr(b.title), qstr(b.author), qstr(b.category), qstr(b.publisher), QString::number(b.totalQty)}, v;
            if (!collectForm(this, QStringLiteral("Cập nhật sách"), {QStringLiteral("Tên sách"), QStringLiteral("Tác giả"), QStringLiteral("Thể loại"), QStringLiteral("Nhà xuất bản"), QStringLiteral("Tổng số bản")}, initial, v))
                return;
            bool ok = false;
            int qty = v[4].toInt(&ok);
            std::string error;
            BookController c(data, librarian);
            if (!ok || !c.update(id, stdstr(v[0]), stdstr(v[1]), stdstr(v[2]), stdstr(v[3]), qty, error))
                QMessageBox::warning(this, QStringLiteral("Không thể cập nhật"), error.empty() ? QStringLiteral("Số lượng không hợp lệ.") : qstr(error));
            else
                statusText->setText(QStringLiteral("Đã cập nhật thông tin sách."));
            refresh();
            return;
        }
}
void MainWindow::disableBook()
{
    std::string id = selectedId(booksTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn sách"), QStringLiteral("Hãy chọn sách cần ngừng lưu hành."));
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Xác nhận"), QStringLiteral("Ngừng lưu hành sách đã chọn?")) != QMessageBox::Yes)
        return;
    BookController c(data, librarian);
    std::string error;
    if (!c.deactivate(id, error))
        QMessageBox::warning(this, QStringLiteral("Không thể thực hiện"), qstr(error));
    else
        statusText->setText(QStringLiteral("Đã ngừng lưu hành sách."));
    refresh();
}
void MainWindow::addReader()
{
    QStringList v;
    if (!collectForm(this, QStringLiteral("Thêm độc giả"), {QStringLiteral("Họ và tên"), QStringLiteral("Số điện thoại (10 số)"), QStringLiteral("Email"), QStringLiteral("Username"), QStringLiteral("Mật khẩu (tối thiểu 6 ký tự)")}, {}, v, true))
        return;
    ReaderController c(data, librarian);
    std::string error;
    if (!c.add(stdstr(v[0]), stdstr(v[1]), stdstr(v[2]), stdstr(v[3]), stdstr(v[4]), error))
        QMessageBox::warning(this, QStringLiteral("Không thể thêm độc giả"), qstr(error));
    else
        QMessageBox::information(this, QStringLiteral("Đã tạo độc giả"), QStringLiteral("Hồ sơ và tài khoản đăng nhập đã được lưu."));
    refresh();
}
void MainWindow::editReader()
{
    std::string id = selectedId(readersTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn độc giả"), QStringLiteral("Hãy chọn độc giả cần cập nhật."));
        return;
    }
    for (int i = 0; i < data.readers.size(); ++i)
        if (data.readers.at(i).id == id)
        {
            const Reader &r = data.readers.at(i);
            std::string username;
            for (int j = 0; j < data.accounts.size(); ++j)
                if (data.accounts.at(j).readerId == id)
                {
                    username = data.accounts.at(j).username;
                    break;
                }
            QStringList initial{qstr(r.fullName), qstr(r.phone), qstr(r.email), qstr(username), QString()}, v;
            if (!collectForm(this, QStringLiteral("Cập nhật độc giả"), {QStringLiteral("Họ và tên"), QStringLiteral("Số điện thoại"), QStringLiteral("Email"), QStringLiteral("Username"), QStringLiteral("Mật khẩu mới (để trống nếu giữ nguyên)")}, initial, v, true))
                return;
            ReaderController c(data, librarian);
            std::string error;
            if (!c.update(id, stdstr(v[0]), stdstr(v[1]), stdstr(v[2]), stdstr(v[3]), stdstr(v[4]), error))
                QMessageBox::warning(this, QStringLiteral("Không thể cập nhật"), qstr(error));
            else
                statusText->setText(QStringLiteral("Đã cập nhật độc giả."));
            refresh();
            return;
        }
}
void MainWindow::disableReader()
{
    std::string id = selectedId(readersTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn độc giả"), QStringLiteral("Hãy chọn độc giả cần khóa."));
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Xác nhận"), QStringLiteral("Khóa tài khoản độc giả đã chọn?")) != QMessageBox::Yes)
        return;
    ReaderController c(data, librarian);
    std::string error;
    if (!c.deactivate(id, error))
        QMessageBox::warning(this, QStringLiteral("Không thể thực hiện"), qstr(error));
    else
        statusText->setText(QStringLiteral("Đã khóa tài khoản độc giả."));
    refresh();
}
void MainWindow::returnBook()
{
    std::string id = selectedId(borrowsTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn phiếu"), QStringLiteral("Hãy chọn phiếu mượn cần ghi nhận trả."));
        return;
    }
    BorrowController c(data, librarian);
    std::string error;
    if (!c.giveBack(id, error))
        QMessageBox::warning(this, QStringLiteral("Không thể trả sách"), qstr(error));
    else
        statusText->setText(QStringLiteral("Đã ghi nhận trả sách."));
    refresh();
}
void MainWindow::updateSelectedDueDate(const QDate &date)
{
    std::string id = selectedId(borrowsTable);
    if (id.empty())
    {
        QMessageBox::information(this, QStringLiteral("Chọn phiếu mượn"), QStringLiteral("Hãy chọn phiếu đang mượn cần đổi hạn trả."));
        return;
    }
    BorrowController c(data, librarian);
    std::string error;
    if (!c.updateDueDate(id, stdstr(date.toString(Qt::ISODate)), error))
        QMessageBox::warning(this, QStringLiteral("Không thể đổi hạn trả"), qstr(error));
    else
        statusText->setText(QStringLiteral("Đã cập nhật hạn trả cho phiếu ") + qstr(id) + QStringLiteral("."));
    refresh();
}
void MainWindow::updateAllDueDates(const QDate &date)
{
    if (QMessageBox::question(this, QStringLiteral("Xác nhận đổi hạn"), QStringLiteral("Áp dụng ngày hạn trả mới cho tất cả phiếu đang mượn?")) != QMessageBox::Yes)
        return;
    BorrowController c(data, librarian);
    std::string error;
    if (!c.updateAllDueDates(stdstr(date.toString(Qt::ISODate)), error))
        QMessageBox::warning(this, QStringLiteral("Không thể đổi hạn trả"), qstr(error));
    else
        statusText->setText(QStringLiteral("Đã cập nhật hạn trả cho toàn bộ phiếu đang mượn."));
    refresh();
}
