/**
 * @file OrderMessageHandler.h
 * @brief 订单消息处理模块
 *
 * 负责解析和处理与顾客订单相关的服务器消息（ORDER_SUCCESS、SEAT_STATE）。
 * 实现IMessageHandler接口，通过依赖注入接收OrderManager进行业务操作。
 *
 * 消息协议：
 * - ORDER_SUCCESS|菜名|单价  -> 调用OrderManager::addDish
 * - SEAT_STATE|座位列表      -> 发出seatStateChanged信号供UI更新
 *
 * 扩展点：新增订单相关消息类型时，在handleMessage中添加分支即可。
 */

#ifndef ORDERMESSAGEHANDLER_H
#define ORDERMESSAGEHANDLER_H

#include <QObject>
#include "IMessageHandler.h"

class OrderManager;

/**
 * @brief 订单消息处理器
 *
 * 解析服务器发送的订单相关消息，委托给OrderManager执行业务操作。
 */
class OrderMessageHandler : public QObject, public IMessageHandler
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数（依赖注入）
     * @param orderManager 订单管理器
     * @param parent 父对象
     */
    explicit OrderMessageHandler(OrderManager *orderManager, QObject *parent = nullptr);

    // IMessageHandler接口实现
    bool handleMessage(const QString &message) override;
    QStringList handledCommands() const override;

signals:
    /**
     * @brief 座位状态变化信号
     * @param seatList 占用座位号列表（逗号分隔）
     */
    void seatStateChanged(const QString &seatList);

private:
    OrderManager *m_orderManager;   // 订单管理器引用

    void log(const QString &message);
};

#endif // ORDERMESSAGEHANDLER_H
