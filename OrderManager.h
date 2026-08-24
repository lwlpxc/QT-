/**
 * @file OrderManager.h
 * @brief 订单业务逻辑模块
 *
 * 管理顾客已点菜品的业务数据和界面展示。
 * 负责菜品添加、删除、总价计算、结算数据生成等核心业务逻辑。
 *
 * 设计要点：
 * - 通过ITcpClient接口发送退菜指令，不直接依赖具体TCP实现
 * - 接受QListWidget和QLabel指针操作界面，实现数据与界面的统一管理
 * - 内部维护订单数据结构(listMenu)，对外提供业务操作接口
 * - 包含错误处理和日志记录
 *
 * 依赖注入：构造时注入ITcpClient、QListWidget、QLabel
 */

#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include <QObject>
#include <QListWidget>
#include <QLabel>
#include <QListWidgetItem>
#include <vector>
#include "ITcpClient.h"

/**
 * @brief 订单业务管理器
 *
 * 管理已点菜品的数据和界面展示，
 * 提供添加、删除、结算等业务操作。
 */
class OrderManager : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 菜品订单数据结构
     */
    struct MenuNameNumber
    {
        QString menuName;    // 菜名
        int menuNumber;      // 数量
        double price;        // 单价
        QLabel *numLabel;    // 界面上显示数量的标签
    };

    /**
     * @brief 构造函数（依赖注入）
     * @param tcpClient TCP通信客户端接口
     * @param listWidget 订单列表控件
     * @param priceLabel 总价显示标签
     * @param parent 父对象
     */
    OrderManager(ITcpClient *tcpClient, QListWidget *listWidget, QLabel *priceLabel,
                 QObject *parent = nullptr);
    ~OrderManager() = default;

    /**
     * @brief 添加一道菜到订单（同名菜自动累加数量）
     * @param dishName 菜名
     * @param price 单价
     */
    void addDish(const QString &dishName, double price);

    /**
     * @brief 在列表底部创建/刷新"删除选中菜品"按钮行
     */
    void createDeleteButton();

    /**
     * @brief 删除选中行对应的菜品（退一份）
     * @param row 选中的行号
     * @return true表示删除成功
     */
    bool removeDish(int row);

    /**
     * @brief 刷新总价显示
     */
    void updateTotalPrice();

    /**
     * @brief 生成结算消息字符串
     * @param seatNum 座位号
     * @return 结算消息（格式：CUSTOM_FINISH_ORDER|座位号|总价|菜名:数量:单价,...）
     */
    QString buildCheckoutMessage(int seatNum);

    /**
     * @brief 清空所有订单数据和界面
     */
    void clear();

    /**
     * @brief 判断订单是否为空
     */
    bool isEmpty() const;

    /**
     * @brief 获取订单菜品数量
     */
    int dishCount() const;

private:
    ITcpClient *m_tcpClient;              // TCP通信接口
    QListWidget *m_listWidget;           // 订单列表控件
    QLabel *m_priceLabel;                // 总价标签
    QListWidgetItem *m_delButton;        // 删除按钮行

    std::vector<MenuNameNumber> m_orderList;  // 已点菜品列表

    /**
     * @brief 记录日志
     */
    void log(const QString &message);
};

#endif // ORDERMANAGER_H
