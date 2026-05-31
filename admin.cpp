#include "admin.h"

// 构造函数
Admin::Admin(const QString &filePath)
    : User(filePath)
{
}

// 增加车辆信息
bool Admin::addCar(const Car &car)
{
    return car.addCar(m_filePath);
}

// 删除车辆信息
bool Admin::deleteCar(const QString &carNum)
{
    return Car::delCar(carNum, m_filePath);
}

// 修改车辆信息
bool Admin::modifyCar(const QString &carNum, const Car &newCar)
{
    return Car::modCar(carNum, newCar, m_filePath);
}

