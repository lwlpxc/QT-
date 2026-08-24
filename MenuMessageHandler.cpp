/**
 * @file MenuMessageHandler.cpp
 * @brief 菜单消息处理模块 - 实现
 *
 * 解析所有MENU_*开头的服务器消息，委托MenuManager处理。
 */

#include "MenuMessageHandler.h"
#include "MenuManager.h"
#include <QDebug>

MenuMessageHandler::MenuMessageHandler(MenuManager *menuManager, QObject *parent)
    : QObject(parent)
    , m_menuManager(menuManager)
{
}

bool MenuMessageHandler::handleMessage(const QString &message)
{
    if(message.isEmpty())
        return false;

    QStringList parts = message.split("|");
    if(parts.isEmpty())
        return false;

    QString cmd = parts.at(0);

    if(cmd == "MENU_SET")
    {
        // 收到一条菜单：菜名|库存数量|价格
        if(parts.size() >= 4)
        {
            QString dishName = parts.at(1);
            int number = parts.at(2).toInt();
            double price = parts.at(3).toDouble();
            m_menuManager->addDish(dishName, number, price);
            log(QString("处理MENU_SET: %1, 库存=%2, 价格=%3").arg(dishName).arg(number).arg(price));
        }
        return true;
    }
    else if(cmd == "MENU_LAST")
    {
        // 菜单发送完毕
        m_menuManager->createAddButton();
        log("处理MENU_LAST: 菜单接收完毕");
        return true;
    }
    else if(cmd == "MENU_UPDATE")
    {
        // 实时库存更新：菜名|新库存
        if(parts.size() >= 3)
        {
            QString dishName = parts.at(1);
            int newNumber = parts.at(2).toInt();
            m_menuManager->updateDishNumber(dishName, newNumber);
            log(QString("处理MENU_UPDATE: %1 -> %2").arg(dishName).arg(newNumber));
        }
        return true;
    }
    else if(cmd == "MENU_UPDATE_PRICE")
    {
        // 实时价格更新：菜名|新价格
        if(parts.size() >= 3)
        {
            QString dishName = parts.at(1);
            double newPrice = parts.at(2).toDouble();
            m_menuManager->updateDishPrice(dishName, newPrice);
            log(QString("处理MENU_UPDATE_PRICE: %1 -> %2").arg(dishName).arg(newPrice));
        }
        return true;
    }
    else if(cmd == "MENU_ADD_SHELF")
    {
        // 菜品上架
        if(parts.size() >= 2)
        {
            QString dishName = parts.at(1);
            m_menuManager->addDishToShelf(dishName);
            log(QString("处理MENU_ADD_SHELF: %1").arg(dishName));
        }
        return true;
    }
    else if(cmd == "MENU_DEL_SHELF")
    {
        // 菜品下架
        if(parts.size() >= 2)
        {
            QString dishName = parts.at(1);
            m_menuManager->removeDishFromShelf(dishName);
            log(QString("处理MENU_DEL_SHELF: %1").arg(dishName));
        }
        return true;
    }

    return false;   // 不属于此处理器管辖范围
}

QStringList MenuMessageHandler::handledCommands() const
{
    return QStringList{"MENU_SET", "MENU_LAST", "MENU_UPDATE", "MENU_UPDATE_PRICE", "MENU_ADD_SHELF", "MENU_DEL_SHELF"};
}

void MenuMessageHandler::log(const QString &message)
{
    qDebug() << "[MenuMessageHandler]" << message;
}
