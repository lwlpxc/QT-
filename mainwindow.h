/**
 * @file mainwindow.h
 * @brief 主窗口 - UI层
 *
 * 顾客点餐主界面，负责UI展示和模块组装。
 * 实际TCP通信委托给TcpClient，消息处理委托给OrderMessageHandler，
 * 订单管理委托给OrderManager，按钮事件委托给MainWindowSlotHandler。
 *
 * 设计要点：
 * - 所有业务模块通过ModuleFactory创建，实现可配置加载
 * - 模块间通过信号槽通信，实现松耦合
 * - 消息路由：TCP数据到达后按\n拆分，分发给各消息处理器
 * - 子窗口nowMenu的创建由requestOpenMenu信号触发
 * - 窗口本身只负责UI初始化、模块组装和消息路由
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QTextEdit>
#include "easyInput/easyinput.h"
#include <QMessageBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QListWidgetItem>

class nowMenu;
class ITcpClient;
class TcpClient;
class OrderManager;
class OrderMessageHandler;
class MainWindowSlotHandler;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // TCP通信事件
    void onTcpConnected();
    void onDataReceived(const QString &data);
    void onTcpError(const QString &error);

    // 消息处理事件
    void onSeatStateChanged(const QString &seatList);

    // 按钮处理信号
    void onOpenMenuRequested();
    void onMessageBoxRequested(const QString &text);

private:
    Ui::MainWindow *ui;

    // 功能模块指针
    ITcpClient *m_tcpClient;
    OrderManager *m_orderManager;
    OrderMessageHandler *m_orderMsgHandler;
    MainWindowSlotHandler *m_slotHandler;

    // 子窗口
    nowMenu *m_nowMenu;

    // 输入法
    easyInput *eInput;
    bool inputFlag;

    // 初始化方法
    void initModules();
    void initUI();
    void connectModules();
    void updateSeatButtons(const QString &seatList);

    // 消息框工具
    void showMessageBox(const QString &text);
};

#endif // MAINWINDOW_H
