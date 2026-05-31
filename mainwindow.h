#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // 构造函数
    MainWindow(QWidget *parent = nullptr);
    // 析构函数
    ~MainWindow();

private slots:
    // 打开普通用户界面
    void openUserWindow();
    // 打开管理员界面
    void openAdminWindow();

private:
    // 初始化数据文件路径
    void initFilePath();
    // 校验管理员登录
    bool checkAdminLogin(bool &canceled);

private:
    Ui::MainWindow *ui;
    QString m_filePath;
};
#endif // MAINWINDOW_H
