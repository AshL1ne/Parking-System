#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "adminwindow.h"
#include "userwindow.h"

#include <QCoreApplication>
#include <QDir>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QFile>

// 构造函数
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("停车场管理系统");
    initFilePath();

    connect(ui->btnUserLogin, &QPushButton::clicked, this, &MainWindow::openUserWindow);
    connect(ui->btnAdminLogin, &QPushButton::clicked, this, &MainWindow::openAdminWindow);
}

// 析构函数
MainWindow::~MainWindow()
{
    delete ui;
}

// 打开普通用户界面
void MainWindow::openUserWindow()
{
    UserWindow dialog(m_filePath, this);
    dialog.exec();
}

// 打开管理员界面
void MainWindow::openAdminWindow()
{
    bool canceled = false;
    if (!checkAdminLogin(canceled)) {
        if (!canceled) {
            QMessageBox::warning(this, "提示", "管理员账号或密码错误。");
        }
        return;
    }

    QMessageBox::information(this, "提示", "管理员登录成功。");
    AdminWindow dialog(m_filePath, this);
    dialog.exec();
}

// 初始化数据文件路径
void MainWindow::initFilePath()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString appCandidate = QDir(appDir).filePath("cars.txt");
    if (QFile::exists(appCandidate)) {
        m_filePath = appCandidate;
        return;
    }

    const QString workCandidate = QDir(QDir::currentPath()).filePath("cars.txt");
    if (QFile::exists(workCandidate)) {
        m_filePath = workCandidate;
        return;
    }

    QDir upDir(appDir);
    if (upDir.cdUp() && upDir.cdUp()) {
        const QString projectDir = upDir.filePath(QCoreApplication::applicationName());
        const QString projectCandidate = QDir(projectDir).filePath("cars.txt");
        if (QFile::exists(projectCandidate)) {
            m_filePath = projectCandidate;
            return;
        }
    }

    m_filePath = appCandidate;
}

// 校验管理员登录
bool MainWindow::checkAdminLogin(bool &canceled)
{
    canceled = false;
    bool ok = false;
    QString userName = QInputDialog::getText(this, "管理员登录", "请输入账号：", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || userName.isEmpty()) {
        canceled = true;
        return false;
    }

    QString password = QInputDialog::getText(this, "管理员登录", "请输入密码：", QLineEdit::Password, "", &ok).trimmed();
    if (!ok || password.isEmpty()) {
        canceled = true;
        return false;
    }

    return userName == "admin" && password == "123456";
}
