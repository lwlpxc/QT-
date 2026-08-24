/**
 * @file OrderMessageHandler.cpp
 * @brief 订单消息处理模块 - 实现
 *
 * 解析ORDER_SUCCESS和SEAT_STATE消息，委托OrderManager处理。
 */

#include "OrderMessageHandler.h"
#include "OrderManager.h"
#include <QDebug>

OrderMessageHandler::OrderMessageHandler(OrderManager *orderManager, QObject *parent)
    : QObject(parent)
    , m_orderManager(orderManager)
{
}

bool OrderMessageHandler::handleMessage(const QString &message)
{
    if(message.isEmpty())
        return false;

    QStringList parts = message.split("|");
    if(parts.isEmpty())
        return false;

    QString cmd = parts.at(0);

    if(cmd == "ORDER_SUCCESS")
    {
        // 点餐成功：菜名|单价
        if(parts.size() >= 3)
        {
            QString dishName = parts.at(1);
            double price = parts.at(2).toDouble();
            m_orderManager->addDish(dishName, price);
            log(QString("处理ORDER_SUCCESS: %1, 价格=%2").arg(dishName).arg(price));
        }
        return true;
    }
    else if(cmd == "SEAT_STATE")
    {
        // 座位占用状态
        if(parts.size() >= 2)
        {
            QString seatList = parts.at(1);
            emit seatStateChanged(seatList);
            log(QString("处理SEAT_STATE: %1").arg(seatList));
        }
        return true;
    }

    return false;   // 不属于此处理器管辖范围
}

QStringList OrderMessageHandler::handledCommands() const
{
    return QStringList{"ORDER_SUCCESS", "SEAT_STATE"};
}

void OrderMessageHandler::log(const QString &message)
{
    qDebug() << "[OrderMessageHandler]" << message;
}
