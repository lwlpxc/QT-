/**
 * @file ModuleFactory.cpp
 * @brief 模块工厂 - 实现
 *
 * 实现所有模块的创建逻辑，集中管理对象实例化。
 */

#include "ModuleFactory.h"
#include "TcpClient.h"
#include "OrderManager.h"
#include "MenuManager.h"
#include "OrderMessageHandler.h"
#include "MenuMessageHandler.h"
#include "MainWindowSlotHandler.h"
#include "NowMenuSlotHandler.h"

// 服务器配置静态实例
static ServerConfig s_serverConfig;

ITcpClient* ModuleFactory::createTcpClient(QObject *parent)
{
    return new TcpClient(parent);
}

OrderManager* ModuleFactory::createOrderManager(ITcpClient *tcpClient,
                                                 QListWidget *listWidget,
                                                 QLabel *priceLabel,
                                                 QObject *parent)
{
    return new OrderManager(tcpClient, listWidget, priceLabel, parent);
}

MenuManager* ModuleFactory::createMenuManager(ITcpClient *tcpClient,
                                               QListWidget *listWidget,
                                               QObject *parent)
{
    return new MenuManager(tcpClient, listWidget, parent);
}

OrderMessageHandler* ModuleFactory::createOrderMessageHandler(OrderManager *orderManager,
                                                              QObject *parent)
{
    return new OrderMessageHandler(orderManager, parent);
}

MenuMessageHandler* ModuleFactory::createMenuMessageHandler(MenuManager *menuManager,
                                                             QObject *parent)
{
    return new MenuMessageHandler(menuManager, parent);
}

MainWindowSlotHandler* ModuleFactory::createMainWindowSlotHandler(ITcpClient *tcpClient,
                                                                   OrderManager *orderManager,
                                                                   QLabel *seatLabel,
                                                                   QObject *parent)
{
    return new MainWindowSlotHandler(tcpClient, orderManager, seatLabel, parent);
}

NowMenuSlotHandler* ModuleFactory::createNowMenuSlotHandler(ITcpClient *tcpClient,
                                                             QObject *parent)
{
    return new NowMenuSlotHandler(tcpClient, parent);
}

ServerConfig& ModuleFactory::serverConfig()
{
    return s_serverConfig;
}
