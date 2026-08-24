/**
 * @file OrderManager.cpp
 * @brief 订单业务逻辑模块 - 实现
 *
 * 实现菜品添加、删除、总价计算、结算等订单管理功能。
 * 通过ITcpClient接口发送退菜指令。
 */

#include "OrderManager.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <algorithm>

OrderManager::OrderManager(ITcpClient *tcpClient, QListWidget *listWidget,
                           QLabel *priceLabel, QObject *parent)
    : QObject(parent)
    , m_tcpClient(tcpClient)
    , m_listWidget(listWidget)
    , m_priceLabel(priceLabel)
    , m_delButton(nullptr)
{
}

void OrderManager::addDish(const QString &dishName, double price)
{
    // 先查找是否已点过这道菜，有则数量+1
    for(MenuNameNumber &item : m_orderList)
    {
        if(item.menuName == dishName)
        {
            log(QString("找到相同菜品，数量+1: %1").arg(dishName));
            item.menuNumber++;
            item.numLabel->setText(QString("剩余数量:%1").arg(item.menuNumber));
            updateTotalPrice();
            return;
        }
    }

    // 新菜品：创建界面项并加入订单列表
    QWidget *itemWidget = new QWidget;
    itemWidget->setStyleSheet("background: transparent;");   // 透明背景让选中高亮透出
    QHBoxLayout *layout = new QHBoxLayout(itemWidget);

    QLabel *nameLabel = new QLabel(dishName);
    QFont font("Microsoft YaHei", 12, QFont::Bold);
    nameLabel->setFont(font);

    MenuNameNumber newDish;
    newDish.menuNumber = 1;
    newDish.menuName = dishName;
    newDish.price = price;
    newDish.numLabel = new QLabel(QString("剩余数量:%1").arg(newDish.menuNumber));

    m_orderList.push_back(newDish);
    MenuNameNumber &temp = m_orderList.back();

    QString priceStr = QString("价格:%1").arg(price);
    QFont labelFont("Microsoft YaHei", 11);
    temp.numLabel->setFont(labelFont);
    QLabel *priceLabel = new QLabel(priceStr);
    priceLabel->setFont(labelFont);

    layout->addWidget(nameLabel);
    layout->addStretch();
    layout->addWidget(temp.numLabel);
    layout->addWidget(priceLabel);

    QListWidgetItem *item = new QListWidgetItem(m_listWidget);
    item->setSizeHint(QSize(0, 80));
    item->setData(Qt::UserRole, dishName);

    // 删除旧删除按钮，添加新菜品行，再重建删除按钮（保证按钮始终在最后）
    delete m_delButton;
    m_listWidget->addItem(item);
    m_listWidget->setItemWidget(item, itemWidget);
    createDeleteButton();

    updateTotalPrice();
}

void OrderManager::createDeleteButton()
{
    QWidget *itemWidget = new QWidget;
    itemWidget->setStyleSheet("background: transparent;");
    QHBoxLayout *layout = new QHBoxLayout(itemWidget);

    QPushButton *delBtn = new QPushButton("删除一份选中菜品");
    delBtn->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; "
        "border-radius: 5px; padding: 8px 20px; }"
        "QPushButton:hover { background-color: #d32f2f; }"
    );

    layout->addStretch();
    layout->addWidget(delBtn);

    m_delButton = new QListWidgetItem(m_listWidget);
    m_delButton->setSizeHint(QSize(0, 80));

    m_listWidget->addItem(m_delButton);
    m_listWidget->setItemWidget(m_delButton, itemWidget);

    // 删除按钮点击逻辑
    connect(delBtn, &QPushButton::clicked, this, [=]() {
        int row = m_listWidget->currentRow();
        if(row >= 0 && row < m_listWidget->count() - 1)
        {
            removeDish(row);
        }
    });
}

bool OrderManager::removeDish(int row)
{
    if(row < 0 || row >= m_listWidget->count() - 1)
        return false;

    QString dishName = m_listWidget->item(row)->data(Qt::UserRole).toString();

    for(MenuNameNumber &item : m_orderList)
    {
        if(item.menuName == dishName)
        {
            if(item.menuNumber == 1)
            {
                log(QString("数量为1，整份退掉: %1").arg(dishName));
                delete m_listWidget->takeItem(row);
                m_orderList.erase(
                    std::remove_if(m_orderList.begin(), m_orderList.end(),
                                   [=](const MenuNameNumber &d) { return d.menuName == dishName; }),
                    m_orderList.end());
            }
            else
            {
                log(QString("数量>1，减1: %1").arg(dishName));
                item.menuNumber--;
                item.numLabel->setText(QString("剩余数量:%1").arg(item.menuNumber));
            }

            // 通知服务器退菜
            QString msg = QString("CUSTOM_DEL_ORDER|%1\n").arg(dishName);
            m_tcpClient->sendData(msg);
            log(QString("发送退菜: %1").arg(msg.trimmed()));

            updateTotalPrice();
            return true;
        }
    }
    return false;
}

void OrderManager::updateTotalPrice()
{
    double total = 0.0;
    for(const MenuNameNumber &item : m_orderList)
    {
        total += item.menuNumber * item.price;
    }
    m_priceLabel->setText(QString("总价：%1元").arg(total));
}

QString OrderManager::buildCheckoutMessage(int seatNum)
{
    double total = 0.0;
    QString items;
    for(const MenuNameNumber &item : m_orderList)
    {
        total += item.menuNumber * item.price;
        items += QString("%1:%2:%3,").arg(item.menuName).arg(item.menuNumber).arg(item.price);
    }
    items.chop(1);   // 去掉末尾逗号
    return QString("CUSTOM_FINISH_ORDER|%1|%2|%3\n").arg(seatNum).arg(total).arg(items);
}

void OrderManager::clear()
{
    m_orderList.clear();
    m_listWidget->clear();
    m_delButton = nullptr;
    createDeleteButton();
    updateTotalPrice();
    log("订单已清空");
}

bool OrderManager::isEmpty() const
{
    return m_orderList.empty();
}

int OrderManager::dishCount() const
{
    return static_cast<int>(m_orderList.size());
}

void OrderManager::log(const QString &message)
{
    qDebug() << "[OrderManager]" << message;
}
