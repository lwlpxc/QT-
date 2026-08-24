/**
 * @file NowMenuSlotHandler.cpp
 * @brief 菜单窗口按钮槽函数模块 - 实现
 *
 * 实现窗口打开时的菜单数据请求等初始化逻辑。
 */

#include "NowMenuSlotHandler.h"
#include <QDebug>

NowMenuSlotHandler::NowMenuSlotHandler(ITcpClient *tcpClient, QObject *parent)
    : QObject(parent)
    , m_tcpClient(tcpClient)
{
}

void NowMenuSlotHandler::requestMenu()
{
    m_tcpClient->sendData("CUSTOM_GET_MENU\n");
    log("已请求菜单数据");
}

void NowMenuSlotHandler::log(const QString &message)
{
    qDebug() << "[NowMenuSlotHandler]" << message;
}
