#ifndef USER_H
#define USER_H

#include "car.h"

// 普通用户类：只具备查询与查看功能
class User
{
public:
    // 构造函数
    explicit User(const QString &filePath);

    // 查询指定车辆信息
    bool findCarByNum(const QString &carNum, Car &outCar) const;

    // 统计停车时长（超过一天与不足一天）
    void getTimeStats(int &overDay, int &underDay) const;

    // 获取数据文件路径
    QString filePath() const;

protected:
    QString m_filePath;
};

#endif // USER_H

