/**
 * @file MenuMessageHandler.h
 * @brief 菜单消息处理模块
 *
 * 负责解析和处理与菜单展示相关的服务器消息。
 * 实现IMessageHandler接口，通过依赖注入接收MenuManager进行业务操作。
 *
 * 消息协议：
 * - MENU_SET|菜名|库存|价格        -> 调用MenuManager::addDish
 * - MENU_LAST                       -> 调用MenuManager::createAddButton
 * - MENU_UPDATE|菜名|新库存         -> 调用MenuManager::updateDishNumber
 * - MENU_UPDATE_PRICE|菜名|新价格   -> 调用MenuManager::updateDishPrice
 * - MENU_ADD_SHELF|菜名             -> 调用MenuManager::addDishToShelf
 * - MENU_DEL_SHELF|菜名             -> 调用MenuManager::removeDishFromShelf
 *
 * 扩展点：新增菜单相关消息类型时，在handleMessage中添加分支即可。
 */

#ifndef MENUMESSAGEHANDLER_H
#define MENUMESSAGEHANDLER_H

#include <QObject>
#include "IMessageHandler.h"

class MenuManager;

/**
 * @brief 菜单消息处理器
 *
 * 解析服务器发送的菜单相关消息，委托给MenuManager执行业务操作。
 */
class MenuMessageHandler : public QObject, public IMessageHandler
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数（依赖注入）
     * @param menuManager 菜单管理器
     * @param parent 父对象
     */
    explicit MenuMessageHandler(MenuManager *menuManager, QObject *parent = nullptr);

    // IMessageHandler接口实现
    bool handleMessage(const QString &message) override;
    QStringList handledCommands() const override;

private:
    MenuManager *m_menuManager;   // 菜单管理器引用

    void log(const QString &message);
};

#endif // MENUMESSAGEHANDLER_H
