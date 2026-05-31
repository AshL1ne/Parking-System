#include "user.h"

#include <QDateTime>

// 构造函数
User::User(const QString &filePath)
    : m_filePath(filePath)
{
}

// 查询指定车辆信息
bool User::findCarByNum(const QString &carNum, Car &outCar) const
{
    return Car::findCar(carNum, outCar, m_filePath);
}

// 统计停车时长（超过一天与不足一天）
void User::getTimeStats(int &overDay, int &underDay) const
{
    QVector<Car> cars = Car::showInfor(m_filePath);
    qint64 nowTime = QDateTime::currentSecsSinceEpoch();
    Car::timeAmount(cars, overDay, underDay, nowTime);
}

// 获取数据文件路径
QString User::filePath() const
{
    return m_filePath;
}
