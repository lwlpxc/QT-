/**
 * @file MainWindowSlotHandler.cpp
 * @brief 主窗口按钮槽函数模块 - 实现
 *
 * 实现座位选择、打开菜单、结账等按钮的点击响应逻辑。
 */

#include "MainWindowSlotHandler.h"
#include "OrderManager.h"
#include <QDebug>
#include <QPushButton>

MainWindowSlotHandler::MainWindowSlotHandler(ITcpClient *tcpClient,
                                             OrderManager *orderManager,
                                             QLabel *seatLabel,
                                             QObject *parent)
    : QObject(parent)
    , m_tcpClient(tcpClient)
    , m_orderManager(orderManager)
    , m_seatLabel(seatLabel)
    , m_currentSeat(-1)
{
}

void MainWindowSlotHandler::setupSeatButtons(QWidget *window)
{
    // 遍历所有按钮，从名字里解析座位号
    const QList<QPushButton*> allBtns = window->findChildren<QPushButton*>();
    for(QPushButton *btn : allBtns)
    {
        QString name = btn->objectName();
        // 功能按钮跳过
        if(name == "pushButton_addmenu" || name == "pushButton_last")
            continue;

        // 从 pushButton_XX 解析座位号
        int seatNum = 0;
        if(name.startsWith("pushButton_"))
        {
            seatNum = name.mid(QString("pushButton_").length()).toInt();
        }
        if(seatNum <= 0)
            continue;

        connect(btn, &QPushButton::clicked, this, [=]() {
            onSeatButtonClicked(seatNum);
        });
    }
    log("座位按钮初始化完成");
}

int MainWindowSlotHandler::currentSeat() const
{
    return m_currentSeat;
}

void MainWindowSlotHandler::onSeatButtonClicked(int seatNum)
{
    m_seatLabel->setText(QString("当前座位：%1号").arg(seatNum));
    m_currentSeat = seatNum;
    log(QString("选择座位: %1").arg(seatNum));
}

void MainWindowSlotHandler::onAddMenuClicked()
{
    log("请求打开点餐菜单");
    emit requestOpenMenu();
}

void MainWindowSlotHandler::onCheckoutClicked()
{
    // 验证是否选座
    if(m_currentSeat <= 0)
    {
        emit requestMessageBox("请先选择一个座位");
        return;
    }
    // 验证订单是否为空
    if(m_orderManager->isEmpty())
    {
        emit requestMessageBox("当前订单还没有菜");
        return;
    }
    // 构建结算消息并发送
    QString msg = m_orderManager->buildCheckoutMessage(m_currentSeat);
    m_tcpClient->sendData(msg);
    log(QString("发送结算订单: %1").arg(msg.trimmed()));

    // 清空订单
    m_orderManager->clear();
}

void MainWindowSlotHandler::log(const QString &message)
{
    qDebug() << "[MainWindowSlotHandler]" << message;
}
