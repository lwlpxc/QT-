/**
 * @file MenuManager.h
 * @brief 菜单展示业务逻辑模块
 *
 * 管理菜单界面中菜品的展示、库存同步、上下架等业务逻辑。
 * 接收服务器推送的菜单数据并实时更新界面。
 *
 * 设计要点：
 * - 通过ITcpClient接口发送点餐指令，不直接依赖具体TCP实现
 * - 接受QListWidget指针操作界面，实现数据与界面的统一管理
 * - 内部维护菜单数据结构(menuDishes)，对外提供业务操作接口
 * - 支持库存实时更新、价格变动、菜品上下架
 * - 包含错误处理和日志记录
 *
 * 依赖注入：构造时注入ITcpClient和QListWidget
 */

#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <QObject>
#include <QListWidget>
#include <QLabel>
#include <QListWidgetItem>
#include <QList>
#include "ITcpClient.h"

/**
 * @brief 菜单展示管理器
 *
 * 管理菜单界面的菜品数据、库存同步和上下架操作。
 */
class MenuManager : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 菜品展示数据结构
     */
    struct MenuDishInfo
    {
        QString dishName;       // 菜名
        int number;             // 当前库存
        QLabel *numLabel;       // 库存数量标签
        QLabel *priceLabel;     // 价格标签
        QListWidgetItem *item;  // 列表项
    };

    /**
     * @brief 构造函数（依赖注入）
     * @param tcpClient TCP通信客户端接口
     * @param listWidget 菜单列表控件
     * @param parent 父对象
     */
    MenuManager(ITcpClient *tcpClient, QListWidget *listWidget, QObject *parent = nullptr);
    ~MenuManager() = default;

    /**
     * @brief 添加一道菜到菜单显示
     * @param dishName 菜名
     * @param number 库存数量
     * @param price 单价
     */
    void addDish(const QString &dishName, int number, double price);

    /**
     * @brief 在列表底部创建/刷新"增加选中菜品"按钮行
     */
    void createAddButton();

    /**
     * @brief 更新菜品库存数量
     * @param dishName 菜名
     * @param newNumber 新库存
     */
    void updateDishNumber(const QString &dishName, int newNumber);

    /**
     * @brief 更新菜品价格
     * @param dishName 菜名
     * @param newPrice 新价格
     */
    void updateDishPrice(const QString &dishName, double newPrice);

    /**
     * @brief 菜品上架（新增到菜单末尾）
     * @param dishName 菜名
     */
    void addDishToShelf(const QString &dishName);

    /**
     * @brief 菜品下架（从菜单移除）
     * @param dishName 菜名
     */
    void removeDishFromShelf(const QString &dishName);

    /**
     * @brief 选中菜品并发送点餐指令（库存-1）
     * @param row 选中的行号
     * @return true表示点餐成功
     */
    bool orderSelectedDish(int row);

private:
    ITcpClient *m_tcpClient;             // TCP通信接口
    QListWidget *m_listWidget;           // 菜单列表控件
    QListWidgetItem *m_addButton;        // 增加按钮行

    QList<MenuDishInfo> m_menuDishes;    // 菜品数据列表

    /**
     * @brief 记录日志
     */
    void log(const QString &message);
};

#endif // MENUMANAGER_H
