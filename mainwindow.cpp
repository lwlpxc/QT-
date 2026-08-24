/**
 * @file mainwindow.cpp
 * @brief 主窗口 - 实现
 *
 * 通过ModuleFactory创建所有业务模块，连接信号槽实现模块间通信。
 * 主窗口负责：UI初始化、模块组装、信号路由、子窗口管理。
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "nowmenu.h"
#include "TcpClient.h"
#include "OrderManager.h"
#include "OrderMessageHandler.h"
#include "MenuMessageHandler.h"
#include "MainWindowSlotHandler.h"
#include "ModuleFactory.h"
#include <QDebug>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_tcpClient(nullptr)
    , m_orderManager(nullptr)
    , m_orderMsgHandler(nullptr)
    , m_slotHandler(nullptr)
    , m_nowMenu(nullptr)
    , eInput(nullptr)
    , inputFlag(false)
{
    ui->setupUi(this);

    // 初始化界面样式和输入法
    initUI();

    // 创建业务模块
    initModules();

    // 连接模块间信号槽
    connectModules();

    // 初始化座位按钮连接
    m_slotHandler->setupSeatButtons(this);

    // 创建订单列表底部的"删除"按钮行
    m_orderManager->createDeleteButton();

    // 连接服务器
    const ServerConfig &config = ModuleFactory::serverConfig();
    m_tcpClient->connectToServer(config.host, config.port);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================== 初始化方法 ====================

void MainWindow::initUI()
{
    // 选中行高亮：自定义控件会盖住默认选中色，必须让itemWidget透明+配选中样式表
    ui->listWidget->setStyleSheet(
        "QListWidget::item { background: transparent; }"
        "QListWidget::item:hover { background: rgba(0,0,0,0.08); }"
        "QListWidget::item:selected { background: rgba(74,144,217,0.85); border-radius: 6px; }"
    );

    // 输入法初始化
    ui->centralwidget->installEventFilter(this);
    eInput = new easyInput(this);
    eInput->installEventFilter(this);
    inputFlag = true;
    ui->centralwidget->setFocus();
}

void MainWindow::initModules()
{
    // 通过工厂创建模块
    m_tcpClient = ModuleFactory::createTcpClient(this);
    m_orderManager = ModuleFactory::createOrderManager(
        m_tcpClient, ui->listWidget, ui->label_allprice, this);
    m_orderMsgHandler = ModuleFactory::createOrderMessageHandler(m_orderManager, this);
    m_slotHandler = ModuleFactory::createMainWindowSlotHandler(
        m_tcpClient, m_orderManager, ui->label_number, this);
}

void MainWindow::connectModules()
{
    // TCP信号 -> MainWindow槽
    auto *tcp = dynamic_cast<TcpClient*>(m_tcpClient);
    if(tcp)
    {
        connect(tcp, &TcpClient::connected, this, &MainWindow::onTcpConnected);
        connect(tcp, &TcpClient::dataReceived, this, &MainWindow::onDataReceived);
        connect(tcp, &TcpClient::errorOccurred, this, &MainWindow::onTcpError);
    }
    else
    {
        qDebug() << "[MainWindow] 警告：TCP客户端类型转换失败，信号无法连接";
    }

    // 订单消息处理器 -> MainWindow（座位状态更新）
    connect(m_orderMsgHandler, &OrderMessageHandler::seatStateChanged,
            this, &MainWindow::onSeatStateChanged);

    // 按钮处理器 -> MainWindow（打开菜单、消息框）
    connect(m_slotHandler, &MainWindowSlotHandler::requestOpenMenu,
            this, &MainWindow::onOpenMenuRequested);
    connect(m_slotHandler, &MainWindowSlotHandler::requestMessageBox,
            this, &MainWindow::onMessageBoxRequested);

    // 固定按钮 -> 按钮处理器
    connect(ui->pushButton_addmenu, &QPushButton::clicked,
            m_slotHandler, &MainWindowSlotHandler::onAddMenuClicked);
    connect(ui->pushButton_last, &QPushButton::clicked,
            m_slotHandler, &MainWindowSlotHandler::onCheckoutClicked);
}

// ==================== TCP通信事件槽 ====================

void MainWindow::onTcpConnected()
{
    m_tcpClient->sendData("GET_SEAT_INFO\n");
    qDebug() << "[MainWindow] 已请求座位信息";
}

void MainWindow::onDataReceived(const QString &data)
{
    // 按\n拆分多条消息（服务器每条消息末尾都有\n，防止粘包）
    QStringList lines = data.split("\n");
    for(const QString &line : lines)
    {
        if(line.isEmpty())
            continue;

        // 路由到订单消息处理器
        m_orderMsgHandler->handleMessage(line);

        // 路由到菜单消息处理器（如果菜单窗口已打开）
        if(m_nowMenu && m_nowMenu->messageHandler())
            m_nowMenu->messageHandler()->handleMessage(line);
    }
}

void MainWindow::onTcpError(const QString &error)
{
    qDebug() << "[MainWindow] TCP连接失败:" << error;
    showMessageBox(QString("连接服务器失败：%1").arg(error));
}

// ==================== 消息处理事件槽 ====================

void MainWindow::onSeatStateChanged(const QString &seatList)
{
    updateSeatButtons(seatList);
}

// ==================== 按钮处理信号槽 ====================

void MainWindow::onOpenMenuRequested()
{
    // 弹出点餐页面：只创建一次，重复点击复用已有窗口
    if(!m_nowMenu)
        m_nowMenu = new nowMenu(m_tcpClient, this);
    m_nowMenu->show();
    m_nowMenu->activateWindow();
}

void MainWindow::onMessageBoxRequested(const QString &text)
{
    showMessageBox(text);
}

// ==================== 工具方法 ====================

void MainWindow::updateSeatButtons(const QString &seatList)
{
    // 先清除所有座位按钮样式
    for(int i = 1; i <= 16; i++)
    {
        QPushButton *btn = findChild<QPushButton*>(QString("pushButton_%1").arg(i));
        if(btn)
            btn->setStyleSheet("");
    }

    if(seatList == "0" || seatList.isEmpty())
        return;

    // 标记已占用的座位
    QStringList seats = seatList.split(",");
    for(const QString &s : seats)
    {
        int seatNum = s.toInt();
        QPushButton *btn = findChild<QPushButton*>(QString("pushButton_%1").arg(seatNum));
        if(btn)
            btn->setStyleSheet("background-color: rgb(0, 0, 0); color: rgb(255, 255, 255);");
    }
}

void MainWindow::showMessageBox(const QString &text)
{
    QMessageBox msgBox;
    msgBox.setText(text);
    msgBox.exec();
}
