#include "nowmenu.h"
#include "ui_nowmenu.h"
#include <QBrush>
#include <QColor>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>

nowMenu::nowMenu(QTcpSocket *socket, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::nowMenu)
    , m_socket(socket)     // 保存
{
    ui->setupUi(this);

    //选中行高亮：自定义控件会盖住默认选中色，必须让 itemWidget 透明 + 配选中样式表
    ui->listWidget->setStyleSheet(
        "QListWidget::item { background: transparent; }"
        "QListWidget::item:hover { background: rgba(0,0,0,0.08); }"
        "QListWidget::item:selected { background: rgba(74,144,217,0.85); border-radius: 6px; }"
    );

    //出现界面就要获取一次表格内容
    //先发送给服务器端口告诉他我来了
    m_socket->write("CUSTOM_GET_MENU\n");
}

//由主窗口转发服务器消息到这里逐条处理（不再直接读 socket，避免两个窗口抢数据）
void nowMenu::onServerMessage(const QString &line)
{
    if(line.isEmpty())
    {
        return;
    }

    QStringList parts = line.split("|");
    if(parts.isEmpty())
    {
        return;
    }

    QString cmd = parts.at(0);

    if(cmd == "MENU_SET")
    {
        //收到一条菜单：菜名|库存数量|价格
        if(parts.size() >= 4)
        {
            QString dishName = parts.at(1);
            int newNumber = parts.at(2).toInt();
            double newPrice = parts.at(3).toDouble();
            addDishItem(dishName, newNumber, newPrice);
        }
    }
    else if(cmd == "MENU_LAST")
    {
        //菜单发送完毕，加上"增加选中菜品"按钮
        qDebug() << "菜单接收完毕";
        addDishBtn();
    }
    else if(cmd == "MENU_UPDATE")
    {
        //服务器广播的实时库存更新：菜名|新库存|价格
        if(parts.size() >= 3)
        {
            QString dishName = parts.at(1);
            int newNumber = parts.at(2).toInt();
            //在已显示的菜单里找到这道菜，刷新数量标签
            for(MenuDishInfo &info : menuDishes)
            {
                if(info.dishName == dishName)
                {

                    //每次修改的时候也要实时修改记录的数量
                    info.Number = newNumber;   // 同步更新内存里的实际库存
                    info.numLabel->setText(QString("剩余数量:%1").arg(newNumber));
                    break;
                }
            }
        }
    }
    else if(cmd == "MENU_UPDATE_PRICE")
    {
        //服务器广播的实时库存更新：菜名|新库存|价格
        if(parts.size() >= 3)
        {
            QString dishName = parts.at(1);
            double newprice = parts.at(2).toDouble();
            //在已显示的菜单里找到这道菜，刷新数量标签
            for(MenuDishInfo &info : menuDishes)
            {
                if(info.dishName == dishName)
                {
                    info.priceLabel->setText(QString("价格:%1").arg(newprice));
                    break;
                }
            }
        }
    }
    else if(cmd == "MENU_ADD_SHELF")
    {
        //服务器广播：这道菜已下架（管理员删除），直接从列表移除
        if(parts.size() >= 2)
        {
            QString dishName = parts.at(1);
            //先删除
            delete addMyBtn;
            addDishItem(dishName, 0, 0.0);
            addDishBtn();
        }
    }
    else if(cmd == "MENU_DEL_SHELF")
    {
        //服务器广播：这道菜要上架
        if(parts.size() >= 2)
        {
            QString dishName = parts.at(1);
            for(int i = 0; i < menuDishes.size(); i++)
            {
                if(menuDishes.at(i).dishName == dishName)
                {
                    //1、从界面列表移除并释放这
                    qDebug()<<"要删除一个菜品";
                    delete ui->listWidget->takeItem(ui->listWidget->row(menuDishes.at(i).item));
                    //2、从记录列表删除对应条目，避免悬空指针
                    menuDishes.removeAt(i);
                    break;
                }
            }
        }
    }
}

//想办法固定这个按钮在最后一行
void nowMenu::addDishBtn()
{
    // ② 最后添加增加菜单按钮行（在循环外面！）
    QWidget *itemWidget = new QWidget;
    QHBoxLayout *layout = new QHBoxLayout(itemWidget);

    QPushButton *addBtn = new QPushButton("增加选中菜品");
    QFont btnFont("Microsoft YaHei", 12, QFont::Bold);
    addBtn->setFont(btnFont);
    addBtn->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; "
        "border-radius: 5px; padding: 8px 20px; }"
        "QPushButton:hover { background-color: #d32f2f; }"
    );

    layout->addStretch();
    layout->addWidget(addBtn);

    addMyBtn = new QListWidgetItem(ui->listWidget);
    addMyBtn->setSizeHint(QSize(0, 80));        // 和菜品行一样高

    ui->listWidget->addItem(addMyBtn);
    ui->listWidget->setItemWidget(addMyBtn, itemWidget);

    // 增加菜品按钮功能
    connect(addBtn, &QPushButton::clicked, this, [=]() {
        int row = ui->listWidget->currentRow();     // 获取选中的行
        if (row >= 0 && row < ui->listWidget->count() - 1) {  // 不能选按钮自己
            //从 item 里取出菜名（只读，不删除）
            QListWidgetItem *curItem = ui->listWidget->item(row);
            QString dishName = curItem->data(Qt::UserRole).toString();

            //根据菜名在内存记录里找到这道菜，读实际库存
            int Number = 0;
            for(MenuDishInfo &info : menuDishes)
            {
                if(info.dishName == dishName)
                {
                    Number = info.Number;
                    break;
                }
            }
            //如果数量为0，提示用户该菜品已售罄
            if(Number <= 0)
            {
                QMessageBox msgBox;
                msgBox.setText("这个菜品已经售空");
                msgBox.exec();
                return;
            }
            for(MenuDishInfo &info : menuDishes)
            {
                if(info.dishName == dishName)
                {
                    info.Number = Number--;
                    break;
                }
            }

            //发送点餐信号给服务器：这份菜的库存-1
            QString msg = QString("CUSTOM_ADD_ORDER|%1\n").arg(dishName);
            m_socket->write(msg.toUtf8());
            qDebug() << "发送点餐:" << msg;
        }
    });
}

//这个菜单只可以观看，不可亵玩
void nowMenu::addDishItem(const QString &dishName,int Number, double Price)
{
    // ① 创建一个自定义 Widget
    QWidget *itemWidget = new QWidget;
    itemWidget->setStyleSheet("background: transparent;");   // 透明背景，让选中高亮透出来
    QHBoxLayout *layout = new QHBoxLayout(itemWidget);

    QLabel *nameLabel = new QLabel(dishName);
    QFont font("Microsoft YaHei", 12, QFont::Bold);
    nameLabel->setFont(font);

    //数量标签和价格标签
    QLabel *numLabel = new QLabel(QString("菜品剩余数量:%1").arg(Number));
    QLabel *priceLabel = new QLabel(QString("菜品价格:%1").arg(Price));
    QFont labelFont("Microsoft YaHei", 11);
    numLabel->setFont(labelFont);
    priceLabel->setFont(labelFont);


    // ② 创建一个 QListWidgetItem 并设置高度
    QListWidgetItem *item = new QListWidgetItem(ui->listWidget);
    item->setSizeHint(QSize(0, 80));   // 行高 50
    item->setData(Qt::UserRole, dishName);   // 把菜名存进 item，下架/删除时能取出来
    item->setData(Qt::UserRole+1, Number);   // 把数量存进 item，下架/删除时能取出来
    // 把价格存进 item，下架/删除时能取出来
    item->setData(Qt::UserRole+2, Price);
    //保存数量标签指针和列表项，收到服务器 MENU_UPDATE / MENU_OFF_SHELF 时能实时刷新
    MenuDishInfo info;
    info.dishName = dishName;
    info.Number = Number;        // 初始化实际库存记录
    info.numLabel = numLabel;
    info.priceLabel = priceLabel;
    info.item = item;
    menuDishes.push_back(info);

    layout->addWidget(nameLabel);
    layout->addStretch();          // 弹性空间，让按钮靠右
    layout->addWidget(numLabel);
    layout->addWidget(priceLabel);

    ui->listWidget->addItem(item);
    ui->listWidget->setItemWidget(item, itemWidget);
}

nowMenu::~nowMenu()
{
    delete ui;
}
