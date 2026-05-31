#include "adminwindow.h"
#include "ui_adminwindow.h"

#include <QAbstractItemView>
#include <QDateTime>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QTableWidgetItem>

// 构造函数
AdminWindow::AdminWindow(const QString &filePath, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AdminWindow)
    , m_admin(filePath)
{
    ui->setupUi(this);
    setupTable();
    fillTable(Car::showInfor(m_admin.filePath()));

    connect(ui->btnAdd, &QPushButton::clicked, this, &AdminWindow::onAddCar);
    connect(ui->btnDelete, &QPushButton::clicked, this, &AdminWindow::onDeleteCar);
    connect(ui->btnModify, &QPushButton::clicked, this, &AdminWindow::onModifyCar);
    connect(ui->btnQuery, &QPushButton::clicked, this, &AdminWindow::onQueryCar);
    connect(ui->btnShowAll, &QPushButton::clicked, this, &AdminWindow::onShowAll);
    connect(ui->btnStats, &QPushButton::clicked, this, &AdminWindow::onStats);
    connect(ui->btnExit, &QPushButton::clicked, this, &AdminWindow::onExit);
}

// 析构函数
AdminWindow::~AdminWindow()
{
    delete ui;
}

// 添加车辆
void AdminWindow::onAddCar()
{
    QString carNum;
    if (!promptCarNum(carNum, "添加车辆")) {
        return;
    }

    QString carType;
    if (!promptCarType(carType, "添加车辆")) {
        return;
    }

    QString color;
    if (!promptCarColor(color, "添加车辆")) {
        return;
    }

    qint64 nowTime = QDateTime::currentSecsSinceEpoch();
    Car car(carNum, carType, color, nowTime);
    if (m_admin.addCar(car)) {
        QMessageBox::information(this, "提示", "添加成功。");
        onShowAll();
    } else {
        QMessageBox::warning(this, "提示", "添加失败，车牌号可能已存在。");
    }
}

// 删除车辆
void AdminWindow::onDeleteCar()
{
    QString carNum;
    if (!promptCarNum(carNum, "删除车辆")) {
        return;
    }

    if (m_admin.deleteCar(carNum)) {
        QMessageBox::information(this, "提示", "删除成功。");
        onShowAll();
    } else {
        QMessageBox::warning(this, "提示", "删除失败，未找到该车牌号。");
    }
}

// 修改车辆
void AdminWindow::onModifyCar()
{
    QString carNum;
    if (!promptCarNum(carNum, "修改车辆")) {
        return;
    }

    Car oldCar;
    if (!m_admin.findCarByNum(carNum, oldCar)) {
        QMessageBox::warning(this, "提示", "未找到该车牌号。");
        return;
    }

    QString carType;
    if (!promptCarType(carType, "修改车辆")) {
        return;
    }

    QString color;
    if (!promptCarColor(color, "修改车辆")) {
        return;
    }

    Car newCar(oldCar.carNum(), carType, color, oldCar.enterTime());
    if (m_admin.modifyCar(carNum, newCar)) {
        QMessageBox::information(this, "提示", "修改成功。");
        onShowAll();
    } else {
        QMessageBox::warning(this, "提示", "修改失败。");
    }
}

// 查询车辆
void AdminWindow::onQueryCar()
{
    QString carNum;
    if (!promptCarNum(carNum, "查询车辆")) {
        return;
    }

    QVector<Car> cars = Car::findCarsByNumFuzzy(carNum, m_admin.filePath());
    if (!cars.isEmpty()) {
        fillTable(cars);
        QMessageBox::information(this, "提示", QString("找到%1辆车，已在表格中显示。").arg(cars.size()));
    } else {
        QMessageBox::warning(this, "提示", "未找到匹配的车牌号。");
    }
}

// 显示所有车辆
void AdminWindow::onShowAll()
{
    QVector<Car> cars = Car::showInfor(m_admin.filePath());
    fillTable(cars);
    QMessageBox::information(this, "提示", "已显示所有车辆信息。");
}

// 统计停车时长
void AdminWindow::onStats()
{
    int overDay = 0;
    int underDay = 0;
    m_admin.getTimeStats(overDay, underDay);

    QMessageBox::information(this, "统计结果",
                             QString("停车超过一天车辆数：%1\n停车不足一天车辆数：%2")
                                 .arg(overDay)
                                 .arg(underDay));
}

// 退出登录
void AdminWindow::onExit()
{
    close();
}

// 初始化表格
void AdminWindow::setupTable()
{
    ui->tableCars->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableCars->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableCars->setSelectionBehavior(QAbstractItemView::SelectRows);
}

// 填充表格数据
void AdminWindow::fillTable(const QVector<Car> &cars)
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
void AdminWindow::showSingleCar(const Car &car)
{
    QVector<Car> cars;
    cars.append(car);
    fillTable(cars);
}

// 获取并校验车牌号输入
bool AdminWindow::promptCarNum(QString &outCarNum, const QString &title)
{
    bool ok = false;
    outCarNum = QInputDialog::getText(this, title, "请输入车牌号：", QLineEdit::Normal, "", &ok).trimmed();
    return ok && !outCarNum.isEmpty();
}

// 获取车辆类型输入
bool AdminWindow::promptCarType(QString &outCarType, const QString &title)
{
    bool ok = false;
    outCarType = QInputDialog::getText(this, title, "请输入车辆类型：", QLineEdit::Normal, "", &ok).trimmed();
    return ok && !outCarType.isEmpty();
}

// 获取车辆颜色输入
bool AdminWindow::promptCarColor(QString &outCarColor, const QString &title)
{
    bool ok = false;
    outCarColor = QInputDialog::getText(this, title, "请输入车辆颜色：", QLineEdit::Normal, "", &ok).trimmed();
    return ok && !outCarColor.isEmpty();
}

// 格式化停车时长
QString AdminWindow::formatDuration(qint64 seconds)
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
