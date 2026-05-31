#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QDialog>

#include "admin.h"

QT_BEGIN_NAMESPACE
namespace Ui { class AdminWindow; }
QT_END_NAMESPACE

// 管理员界面
class AdminWindow : public QDialog
{
    Q_OBJECT

public:
    // 构造函数
    explicit AdminWindow(const QString &filePath, QWidget *parent = nullptr);
    // 析构函数
    ~AdminWindow();

private slots:
    // 添加车辆
    void onAddCar();
    // 删除车辆
    void onDeleteCar();
    // 修改车辆
    void onModifyCar();
    // 查询车辆
    void onQueryCar();
    // 显示所有车辆
    void onShowAll();
    // 统计停车时长
    void onStats();
    // 退出登录
    void onExit();

private:
    // 初始化表格
    void setupTable();
    // 填充表格数据
    void fillTable(const QVector<Car> &cars);
    // 显示单辆车信息
    void showSingleCar(const Car &car);
    // 获取并校验车牌号输入
    bool promptCarNum(QString &outCarNum, const QString &title);
    // 获取车辆类型输入
    bool promptCarType(QString &outCarType, const QString &title);
    // 获取车辆颜色输入
    bool promptCarColor(QString &outCarColor, const QString &title);
    // 格式化停车时长
    static QString formatDuration(qint64 seconds);

private:
    Ui::AdminWindow *ui;
    Admin m_admin;
};

#endif // ADMINWINDOW_H

