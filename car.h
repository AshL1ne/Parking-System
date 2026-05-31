#ifndef CAR_H
#define CAR_H

#include <QString>
#include <QVector>

// 汽车类：包含车辆属性与文件读写相关操作
class Car
{
public:
    // 构造函数
    Car();
    Car(const QString &carNum, const QString &carType, const QString &color, qint64 enterTime);

    // 获取车辆属性
    QString carNum() const;
    QString carType() const;
    QString color() const;
    qint64 enterTime() const;

    // 添加车辆信息（将当前对象写入文件）
    bool addCar(const QString &filePath) const;

    // 删除车辆信息（临时文件 + 覆盖原文件）
    static bool delCar(const QString &carNum, const QString &filePath);

    // 查找车辆信息
    static bool findCar(const QString &carNum, Car &outCar, const QString &filePath);

    // 查找车辆信息（模糊匹配车牌号，忽略大小写）
    static QVector<Car> findCarsByNumFuzzy(const QString &keyword, const QString &filePath);

    // 修改车辆信息（临时文件 + 覆盖原文件）
    static bool modCar(const QString &carNum, const Car &newCar, const QString &filePath);

    // 统计停车时长：超过一天与不足一天
    static void timeAmount(const QVector<Car> &cars, int &overDay, int &underDay, qint64 nowTime);

    // 显示所有车辆信息（读取文件）
    static QVector<Car> showInfor(const QString &filePath);

    // 保存车辆信息到文件（覆盖写入）
    static bool saveInfor(const QVector<Car> &cars, const QString &filePath);

    // 将对象序列化为一行文本
    QString toLine() const;

    // 计算停车时长（秒）
    static qint64 calcParkingSeconds(qint64 enterTime, qint64 nowTime);

    // 计算停车费用（元）
    static int calcParkingFee(qint64 enterTime, qint64 nowTime);

    // 格式化入库时间
    static QString formatEnterTime(qint64 enterTime);

private:
    QString m_carNum;
    QString m_carType;
    QString m_color;
    qint64 m_enterTime;
};

#endif // CAR_H

