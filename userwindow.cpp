#include "userwindow.h"
#include "ui_userwindow.h"

#include <QAbstractItemView>
#include <QDateTime>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QTableWidgetItem>

// 构造函数
UserWindow::UserWindow(const QString &filePath, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UserWindow)
    , m_user(filePath)
{
    ui->setupUi(this);
    setupTable();
    fillTable(Car::showInfor(m_user.filePath()));

    connect(ui->btnShowAll, &QPushButton::clicked, this, &UserWindow::onShowAll);
    connect(ui->btnQuery, &QPushButton::clicked, this, &UserWindow::onQuery);
    connect(ui->btnShowDuration, &QPushButton::clicked, this, &UserWindow::onShowDuration);
    connect(ui->btnBackMain, &QPushButton::clicked, this, &UserWindow::onBackMain);
}

// 析构函数
UserWindow::~UserWindow()
{
    delete ui;
}

// 查看所有车辆
void UserWindow::onShowAll()
{
    QVector<Car> cars = Car::showInfor(m_user.filePath());
    fillTable(cars);
    QMessageBox::information(this, "提示", "已显示所有车辆信息。");
}

// 查询车辆
void UserWindow::onQuery()
{
    bool ok = false;
    QString carNum = QInputDialog::getText(this, "查询车辆", "请输入车牌号：", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || carNum.isEmpty()) {
        return;
    }

    QVector<Car> cars = Car::findCarsByNumFuzzy(carNum, m_user.filePath());
    if (!cars.isEmpty()) {
        fillTable(cars);
        QMessageBox::information(this, "提示", QString("找到%1辆车，已在表格中显示。").arg(cars.size()));
    } else {
        QMessageBox::warning(this, "提示", "未找到匹配的车牌号。");
    }
}

// 查看停车时长
void UserWindow::onShowDuration()
{
    bool ok = false;
    QString carNum = QInputDialog::getText(this, "查看停车时长", "请输入车牌号（留空表示统计全部）：", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok) {
        return;
    }

    qint64 nowTime = QDateTime::currentSecsSinceEpoch();
    if (carNum.isEmpty()) {
        int overDay = 0;
        int underDay = 0;
        m_user.getTimeStats(overDay, underDay);
        QMessageBox::information(this, "统计结果",
                                 QString("停车超过一天车辆数：%1\n停车不足一天车辆数：%2")
                                     .arg(overDay)
                                     .arg(underDay));
        return;
    }

    Car car;
    if (m_user.findCarByNum(carNum, car)) {
        qint64 seconds = Car::calcParkingSeconds(car.enterTime(), nowTime);
        QString durationText = formatDuration(seconds);
        int fee = Car::calcParkingFee(car.enterTime(), nowTime);
        QMessageBox::information(this, "停车时长",
                                 QString("车牌号：%1\n停车时长：%2\n停车费用：%3 元")
                                     .arg(car.carNum())
                                     .arg(durationText)
                                     .arg(fee));
    } else {
        QMessageBox::warning(this, "提示", "未找到该车牌号。");
    }
}

// 返回主菜单
void UserWindow::onBackMain()
{
    close();
}

// 初始化表格
void UserWindow::setupTable()
{
    ui->tableCars->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableCars->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableCars->setSelectionBehavior(QAbstractItemView::SelectRows);
}

// 填充表格数据
void UserWindow::fillTable(const QVector<Car> &cars)
{
    ui->tableCars->setRowCount(0);
    qint64 nowTime = QDateTime::currentSecsSinceEpoch();

    for (int i = 0; i < cars.size(); ++i) {
        const Car &car = cars.at(i);
        ui->tableCars->insertRow(i);

        qint64 seconds = Car::calcParkingSeconds(car.enterTime(), nowTime);
        QString durationText = formatDuration(seconds);
        int fee = Car::calcParkingFee(car.enterTime(), nowTime);

        ui->tableCars->setItem(i, 0, new QTableWidgetItem(car.carNum()));
        ui->tableCars->setItem(i, 1, new QTableWidgetItem(car.carType()));
        ui->tableCars->setItem(i, 2, new QTableWidgetItem(car.color()));
        ui->tableCars->setItem(i, 3, new QTableWidgetItem(Car::formatEnterTime(car.enterTime())));
        ui->tableCars->setItem(i, 4, new QTableWidgetItem(durationText));
        ui->tableCars->setItem(i, 5, new QTableWidgetItem(QString::number(fee)));
    }
}

// 显示单辆车信息
void UserWindow::showSingleCar(const Car &car)
{
    QVector<Car> cars;
    cars.append(car);
    fillTable(cars);
}

// 格式化停车时长
QString UserWindow::formatDuration(qint64 seconds)
{
    qint64 totalMinutes = seconds / 60;
    qint64 totalHours = totalMinutes / 60;
    qint64 days = totalHours / 24;

    if (days > 0) {
        qint64 hours = totalHours % 24;
        return QString("%1天%2小时").arg(days).arg(hours);
    }

    qint64 hours = totalHours;
    qint64 minutes = totalMinutes % 60;
    return QString("%1小时%2分钟").arg(hours).arg(minutes);
}
