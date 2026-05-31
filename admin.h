#ifndef ADMIN_H
#define ADMIN_H

#include "user.h"

// 管理员类：在普通用户功能基础上增加增删改功能
class Admin : public User
{
public:
    // 构造函数
    explicit Admin(const QString &filePath);

    // 增加车辆信息
    bool addCar(const Car &car);

    // 删除车辆信息
    bool deleteCar(const QString &carNum);

    // 修改车辆信息
    bool modifyCar(const QString &carNum, const Car &newCar);
};

#endif // ADMIN_H

