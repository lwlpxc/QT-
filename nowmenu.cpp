/**
 * @file nowmenu.cpp
 * @brief 菜单窗口 - 实现
 *
 * 通过ModuleFactory创建业务模块，委托各模块处理具体逻辑。
 * 窗口本身只负责UI初始化和模块组装。
 */

#include "nowmenu.h"
#include "ui_nowmenu.h"
#include "MenuManager.h"
#include "MenuMessageHandler.h"
#include "NowMenuSlotHandler.h"
#include "ModuleFactory.h"
#include <QDebug>

nowMenu::nowMenu(ITcpClient *tcpClient, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::nowMenu)
    , m_menuManager(nullptr)
    , m_menuMsgHandler(nullptr)
    , m_slotHandler(nullptr)
{
    ui->setupUi(this);

    // 组装业务模块
    initModules(tcpClient);

    // 初始化界面样式
    initUI();

    // 窗口打开时请求菜单数据
    m_slotHandler->requestMenu();
}

nowMenu::~nowMenu()
{
    delete ui;
}

void nowMenu::initModules(ITcpClient *tcpClient)
{
    // 通过工厂创建模块，依赖注入tcpClient
    m_menuManager = ModuleFactory::createMenuManager(tcpClient, ui->listWidget, this);
    m_menuMsgHandler = ModuleFactory::createMenuMessageHandler(m_menuManager, this);
    m_slotHandler = ModuleFactory::createNowMenuSlotHandler(tcpClient, this);
}

void nowMenu::initUI()
{
    // 选中行高亮：自定义控件会盖住默认选中色，必须让itemWidget透明+配选中样式表
    ui->listWidget->setStyleSheet(
        "QListWidget::item { background: transparent; }"
        "QListWidget::item:hover { background: rgba(0,0,0,0.08); }"
        "QListWidget::item:selected { background: rgba(74,144,217,0.85); border-radius: 6px; }"
    );
}

MenuMessageHandler* nowMenu::messageHandler() const
{
    return m_menuMsgHandler;
}
