#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QDialog>

#include "user.h"

QT_BEGIN_NAMESPACE
namespace Ui { class UserWindow; }
QT_END_NAMESPACE

// 普通用户界面
class UserWindow : public QDialog
{
    Q_OBJECT

public:
    // 构造函数
    explicit UserWindow(const QString &filePath, QWidget *parent = nullptr);
    // 析构函数
    ~UserWindow();

private slots:
    // 查看所有车辆
    void onShowAll();
    // 查询车辆
    void onQuery();
    // 查看停车时长
    void onShowDuration();
    // 返回主菜单
    void onBackMain();

private:
    // 初始化表格
    void setupTable();
    // 填充表格数据
    void fillTable(const QVector<Car> &cars);
    // 显示单辆车信息
    void showSingleCar(const Car &car);
    // 格式化停车时长
    static QString formatDuration(qint64 seconds);

private:
    Ui::UserWindow *ui;
    User m_user;
};

#endif // USERWINDOW_H
