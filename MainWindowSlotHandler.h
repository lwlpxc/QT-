/**
 * @file MainWindowSlotHandler.h
 * @brief 主窗口按钮槽函数模块
 *
 * 专门处理MainWindow中按钮的点击事件逻辑，与界面创建解耦。
 * 包括：座位选择、打开点餐菜单、结账结算等按钮槽函数。
 *
 * 设计要点：
 * - 通过依赖注入接收OrderManager和ITcpClient，不直接创建业务对象
 * - 通过信号通知MainWindow执行需要主窗口介入的操作（如创建子窗口）
 * - 座位状态管理由本模块负责，对外提供查询接口
 * - 包含错误处理和日志记录
 *
 * 扩展点：新增按钮时，在此类中添加对应的槽函数即可。
 */

#ifndef MAINWINDOWSLOTHANDLER_H
#define MAINWINDOWSLOTHANDLER_H

#include <QObject>
#include <QLabel>
#include "ITcpClient.h"

class OrderManager;

/**
 * @brief 主窗口按钮事件处理器
 *
 * 管理MainWindow中所有按钮的点击响应逻辑，
 * 通过信号与MainWindow通信实现松耦合。
 */
class MainWindowSlotHandler : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数（依赖注入）
     * @param tcpClient TCP通信接口
     * @param orderManager 订单管理器
     * @param seatLabel 座位号显示标签
     * @param parent 父对象
     */
    MainWindowSlotHandler(ITcpClient *tcpClient, OrderManager *orderManager,
                          QLabel *seatLabel, QObject *parent = nullptr);

    /**
     * @brief 初始化座位按钮连接
     * 遍历窗口中所有命名符合pushButton_数字的按钮，连接点击信号
     * @param window 主窗口指针
     */
    void setupSeatButtons(QWidget *window);

    /**
     * @brief 获取当前选中的座位号
     * @return 座位号，-1表示未选座
     */
    int currentSeat() const;

public slots:
    /**
     * @brief 座位按钮被点击
     * @param seatNum 座位编号
     */
    void onSeatButtonClicked(int seatNum);

    /**
     * @brief "打开点餐菜单"按钮被点击
     */
    void onAddMenuClicked();

    /**
     * @brief "结账"按钮被点击
     */
    void onCheckoutClicked();

signals:
    /**
     * @brief 请求打开点餐菜单窗口
     * MainWindow接收此信号后创建/显示nowMenu窗口
     */
    void requestOpenMenu();

    /**
     * @brief 请求显示消息对话框
     * @param text 主消息文本
     */
    void requestMessageBox(const QString &text);

private:
    ITcpClient *m_tcpClient;        // TCP通信接口
    OrderManager *m_orderManager;  // 订单管理器
    QLabel *m_seatLabel;           // 座位号标签
    int m_currentSeat;             // 当前选中的座位号

    void log(const QString &message);
};

#endif // MAINWINDOWSLOTHANDLER_H
