#include "car.h"

#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QtMath>

// 构造函数
Car::Car()
    : m_enterTime(0)
{
}

// 构造函数
Car::Car(const QString &carNum, const QString &carType, const QString &color, qint64 enterTime)
    : m_carNum(carNum)
    , m_carType(carType)
    , m_color(color)
    , m_enterTime(enterTime)
{
}

// 获取车牌号
QString Car::carNum() const
{
    return m_carNum;
}

// 获取车辆类型
QString Car::carType() const
{
    return m_carType;
}

// 获取车辆颜色
QString Car::color() const
{
    return m_color;
}

// 获取入库时间戳
qint64 Car::enterTime() const
{
    return m_enterTime;
}

// 添加车辆信息（将当前对象写入文件）
bool Car::addCar(const QString &filePath) const
{
    Car existing;
    if (findCar(m_carNum, existing, filePath)) {
        return false;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << toLine() << "\n";
    return true;
}

// 删除车辆信息（临时文件 + 覆盖原文件）
bool Car::delCar(const QString &carNum, const QString &filePath)
{
    QFile src(filePath);
    if (!src.exists()) {
        return false;
    }
    if (!src.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QString tempPath = filePath + ".tmp";
    QFile temp(tempPath);
    if (!temp.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&src);
    QTextStream out(&temp);
    in.setCodec("UTF-8");
    out.setCodec("UTF-8");

    bool removed = false;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }
        QStringList parts = line.split(",");
        if (parts.size() < 4) {
            continue;
        }
        QString currentNum = parts.at(0).trimmed();
        if (currentNum == carNum) {
            removed = true;
            continue;
        }
        out << line << "\n";
    }

    src.close();
    temp.close();

    if (!removed) {
        temp.remove();
        return false;
    }

    if (QFile::exists(filePath) && !QFile::remove(filePath)) {
        return false;
    }
    return QFile::rename(tempPath, filePath);
}

// 查找车辆信息
bool Car::findCar(const QString &carNum, Car &outCar, const QString &filePath)
{
    QFile file(filePath);
    if (!file.exists()) {
        return false;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }
        QStringList parts = line.split(",");
        if (parts.size() < 4) {
            continue;
        }

        QString currentNum = parts.at(0).trimmed();
        if (currentNum == carNum) {
            QString type = parts.at(1).trimmed();
            QString color = parts.at(2).trimmed();
            qint64 time = parts.at(3).trimmed().toLongLong();
            outCar = Car(currentNum, type, color, time);
            return true;
        }
    }

    return false;
}

// 查找车辆信息（模糊匹配车牌号，忽略大小写）
QVector<Car> Car::findCarsByNumFuzzy(const QString &keyword, const QString &filePath)
{
    QVector<Car> result;
    if (keyword.trimmed().isEmpty()) {
        return result;
    }

    const QVector<Car> cars = showInfor(filePath);
    for (const Car &car : cars) {
        if (car.carNum().contains(keyword, Qt::CaseInsensitive)) {
            result.append(car);
        }
    }

    return result;
}

// 修改车辆信息（临时文件 + 覆盖原文件）
bool Car::modCar(const QString &carNum, const Car &newCar, const QString &filePath)
{
    QFile src(filePath);
    if (!src.exists()) {
        return false;
    }
    if (!src.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QString tempPath = filePath + ".tmp";
    QFile temp(tempPath);
    if (!temp.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&src);
    QTextStream out(&temp);
    in.setCodec("UTF-8");
    out.setCodec("UTF-8");

    bool modified = false;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }
        QStringList parts = line.split(",");
        if (parts.size() < 4) {
            continue;
        }

        QString currentNum = parts.at(0).trimmed();
        if (currentNum == carNum) {
            out << newCar.toLine() << "\n";
            modified = true;
        } else {
            out << line << "\n";
        }
    }

    src.close();
    temp.close();

    if (!modified) {
        temp.remove();
        return false;
    }

    if (QFile::exists(filePath) && !QFile::remove(filePath)) {
        return false;
    }
    return QFile::rename(tempPath, filePath);
}

// 统计停车时长：超过一天与不足一天
void Car::timeAmount(const QVector<Car> &cars, int &overDay, int &underDay, qint64 nowTime)
{
    overDay = 0;
    underDay = 0;
    const qint64 daySeconds = 24 * 3600;

    for (const Car &car : cars) {
        qint64 seconds = calcParkingSeconds(car.enterTime(), nowTime);
        if (seconds >= daySeconds) {
            ++overDay;
        } else {
            ++underDay;
        }
    }
}

// 显示所有车辆信息（读取文件）
QVector<Car> Car::showInfor(const QString &filePath)
{
    QVector<Car> cars;
    QFile file(filePath);
    if (!file.exists()) {
        return cars;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return cars;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }
        QStringList parts = line.split(",");
        if (parts.size() < 4) {
            continue;
        }

        QString currentNum = parts.at(0).trimmed();
        QString type = parts.at(1).trimmed();
        QString color = parts.at(2).trimmed();
        qint64 time = parts.at(3).trimmed().toLongLong();
        cars.append(Car(currentNum, type, color, time));
    }

    return cars;
}

// 保存车辆信息到文件（覆盖写入）
bool Car::saveInfor(const QVector<Car> &cars, const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");
    for (const Car &car : cars) {
        out << car.toLine() << "\n";
    }

    return true;
}

// 将对象序列化为一行文本
QString Car::toLine() const
{
    return QString("%1,%2,%3,%4").arg(m_carNum, m_carType, m_color).arg(m_enterTime);
}

// 计算停车时长（秒）
qint64 Car::calcParkingSeconds(qint64 enterTime, qint64 nowTime)
{
    qint64 seconds = nowTime - enterTime;
    if (seconds < 0) {
        seconds = 0;
    }
    return seconds;
}

// 计算停车费用（元）
int Car::calcParkingFee(qint64 enterTime, qint64 nowTime)
{
    qint64 secondsLeft = calcParkingSeconds(enterTime, nowTime);
    if (secondsLeft == 0) {
        return 0;
    }

    const qint64 daySeconds = 24 * 3600;
    int totalFee = 0;
    while (secondsLeft > 0) {
        qint64 chunk = qMin(daySeconds, secondsLeft);
        int hours = qCeil(static_cast<double>(chunk) / 3600.0);
        int fee = hours * 5;
        if (fee > 50) {
            fee = 50;
        }
        totalFee += fee;
        secondsLeft -= chunk;
    }

    return totalFee;
}

// 格式化入库时间
QString Car::formatEnterTime(qint64 enterTime)
{
    return QDateTime::fromSecsSinceEpoch(enterTime).toString("yyyy-MM-dd HH:mm:ss");
}
