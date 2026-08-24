/**
 * @file nowmenu.h
 * @brief 菜单窗口 - UI层
 *
 * 菜单浏览窗口，负责UI展示和模块组装。
 * 实际业务逻辑委托给MenuManager、消息处理委托给MenuMessageHandler、
 * 按钮事件委托给NowMenuSlotHandler。
 *
 * 设计要点：
 * - 通过依赖注入接收ITcpClient，不直接创建TCP对象
 * - 通过ModuleFactory创建子模块，实现可配置加载
 * - 对外暴露MenuMessageHandler供MainWindow路由消息
 * - 窗口本身只负责UI初始化和模块组装
 */

#ifndef NOWMENU_H
#define NOWMENU_H

#include <QMainWindow>
#include <QLabel>
#include <QListWidgetItem>
#include "ITcpClient.h"

namespace Ui {
class nowMenu;
}

class MenuManager;
class MenuMessageHandler;
class NowMenuSlotHandler;

class nowMenu : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数（依赖注入）
     * @param tcpClient TCP通信接口（由MainWindow注入，共享同一个连接）
     * @param parent 父窗口
     */
    explicit nowMenu(ITcpClient *tcpClient, QWidget *parent = nullptr);
    ~nowMenu();

    /**
     * @brief 获取菜单消息处理器
     * MainWindow通过此方法获取处理器，用于路由服务器消息
     * @return 菜单消息处理器指针
     */
    MenuMessageHandler* messageHandler() const;

private:
    Ui::nowMenu *ui;

    // 业务模块（通过工厂创建，依赖注入ITcpClient）
    MenuManager *m_menuManager;
    MenuMessageHandler *m_menuMsgHandler;
    NowMenuSlotHandler *m_slotHandler;

    void initModules(ITcpClient *tcpClient);
    void initUI();
};

#endif // NOWMENU_H
