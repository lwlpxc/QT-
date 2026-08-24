/**
 * @file NowMenuSlotHandler.h
 * @brief 菜单窗口按钮槽函数模块
 *
 * 专门处理nowMenu窗口中的按钮事件和初始化逻辑。
 * 包括：打开窗口时请求菜单数据等。
 *
 * 设计要点：
 * - 通过依赖注入接收ITcpClient，发送请求指令
 * - 菜单中动态创建的"增加选中菜品"按钮由MenuManager管理，
 *   本模块负责窗口级初始化操作和未来固定按钮的扩展
 * - 包含错误处理和日志记录
 *
 * 扩展点：新增菜单窗口按钮时，在此类中添加对应的槽函数即可。
 */

#ifndef NOWMENUSLOTHANDLER_H
#define NOWMENUSLOTHANDLER_H

#include <QObject>
#include "ITcpClient.h"

/**
 * @brief 菜单窗口事件处理器
 *
 * 处理nowMenu窗口的初始化请求和按钮事件。
 */
class NowMenuSlotHandler : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数（依赖注入）
     * @param tcpClient TCP通信接口
     * @param parent 父对象
     */
    explicit NowMenuSlotHandler(ITcpClient *tcpClient, QObject *parent = nullptr);

public slots:
    /**
     * @brief 窗口打开时请求菜单数据
     * 向服务器发送CUSTOM_GET_MENU指令
     */
    void requestMenu();

private:
    ITcpClient *m_tcpClient;   // TCP通信接口

    void log(const QString &message);
};

#endif // NOWMENUSLOTHANDLER_H
