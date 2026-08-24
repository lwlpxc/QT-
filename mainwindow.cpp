#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "nowmenu.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainWindowInit();

    order();

    //选中行高亮：自定义控件会盖住默认选中色，必须让 itemWidget 透明 + 配选中样式表
    ui->listWidget->setStyleSheet(
        "QListWidget::item { background: transparent; }"
        "QListWidget::item:hover { background: rgba(0,0,0,0.08); }"
        "QListWidget::item:selected { background: rgba(74,144,217,0.85); border-radius: 6px; }"
    );

    delDishItem();

    m_nowMenu = nullptr;   // 初始化弹窗指针，防止未定义行为

    currentSeat = -1;   // -1 表示还没有选择座位

    // ==================== TCP 连接服务器 ====================
    tcpSocket = new QTcpSocket;
    tcpSocket->connectToHost(QHostAddress("192.168.61.143"), 8888);
    connect(tcpSocket, &QTcpSocket::connected, this, &MainWindow::onConnectedSlot);
    connect(tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error),
            this, &MainWindow::onErrorSlot);
    connect(tcpSocket, &QTcpSocket::readyRead, this, &MainWindow::onRecvDataSlot);

}

void MainWindow::onErrorSlot()
{
    //只有真正连接失败（服务器没启动、IP/端口错误、网络不通）才会走到这里
    qDebug() << "TCP连接失败:" << tcpSocket->errorString();
    EazeMessbox(QString("连接服务器失败：%1").arg(tcpSocket->errorString()), false, "");
}

void MainWindow::order()
{
    //座位号按钮自动连接：按下哪个按钮，label_number 就显示"当前座位：X号"
    //遍历所有按钮，从名字里解析座位号，自动跳过"加单/结算"等无编号或功能按钮
    const QList<QPushButton*> allBtns = this->findChildren<QPushButton*>();
    for(QPushButton *btn : allBtns)
    {
        QString name = btn->objectName();
        //功能按钮跳过（加单/结算等非选座按钮）
        if(name == "pushButton_addmenu" || name == "pushButton_last")
        {
            continue;
        }
        //从 pushButton_XX 解析座位号
        int seatNum = 0;
        if(name.startsWith("pushButton_"))
        {
            //不要pushButton_长度，只取数字部分
            seatNum = name.mid(QString("pushButton_").length()).toInt();
        }
        if(seatNum <= 0)
        {
            continue;   // 无编号的 pushButton 跳过
        }

        connect(btn, &QPushButton::clicked, this, [=]() {
            ui->label_number->setText(QString("当前座位：%1号").arg(seatNum));
            currentSeat = seatNum;   // 记住座位号，结算的时候要用
            qDebug() << "选择座位:" << seatNum;
        });
    }

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onConnectedSlot()
{
    tcpSocket->write("GET_SEAT_INFO\n");
    qDebug() << "已请求座位信息";
}

void MainWindow::onRecvDataSlot()
{
    QByteArray data = tcpSocket->readAll();
    QString msg = QString::fromUtf8(data);

    // 按 \n 拆分多条消息（服务器每条消息末尾都有 \n，防止粘包）
    QStringList lines = msg.split("\n");
    for(const QString &line : lines)
    {
        if(line.isEmpty()) continue;

        // 转发给点餐弹窗（如果已打开）
        if(m_nowMenu)
            m_nowMenu->onServerMessage(line);

        QStringList parts = line.split("|");
        if(parts.isEmpty()) continue;
        QString cmd = parts.at(0);

        // ==================== 点餐响应 ====================
        if(cmd == "ORDER_SUCCESS")
        {
            // 点餐成功：菜名|单价
            if(parts.size() >= 3)
            {
                addDishItem(parts.at(1), parts.at(2).toDouble());
            }
        }
        else if(cmd == "SEAT_STATE")
        {
            // 座位占用状态更新
            if(parts.size() >= 2)
                updateSeatButtons(parts.at(1));
        }
    }
}

void MainWindow::EazeMessbox(QString YouSay, bool IsTip, QString YouTip)
{
    QMessageBox msgBox;
    //设置消息对话框的文本
    msgBox.setText(YouSay);
    if(IsTip)
    {
        //提示
        msgBox.setInformativeText(YouTip);
    }

    //以模态的方式显示消息对话框
    msgBox.exec();
}

//也是只可以看一下的页面
void MainWindow::addDishItem(const QString &dishName,double Price)
{
    // ① 创建一个自定义 Widget
    QWidget *itemWidget = new QWidget;
    itemWidget->setStyleSheet("background: transparent;");   // 透明背景，让选中高亮透出来
    QHBoxLayout *layout = new QHBoxLayout(itemWidget);

    QLabel *nameLabel = new QLabel(dishName);
    QFont font("Microsoft YaHei", 12, QFont::Bold);
    nameLabel->setFont(font);

    //开始遍历每个菜品的名字，如果是一样的菜品，就应该再表格后面*2
    for(struct MenuNameNumber &val : listMenu)
    {
        if(val.menuName==dishName)
        {
            qDebug() << "找到相同的";
            //数量+1
            val.menuNumber++;
            //同步更新界面上对应的数量标签
            val.numLabel->setText(QString("数量:%1").arg(val.menuNumber));
            //加菜后刷新一次总价
            updateTotalPrice();

            return;
        }
    }

    struct MenuNameNumber temp;
    temp.menuNumber=1;
    temp.menuName=dishName;
    temp.Price=Price;      // 保存单价，计算总价用

    // 保存数量标签
    temp.numLabel = new QLabel(QString("剩余数量:%1").arg(temp.menuNumber));

    //每一次增加在页面里面都要存储菜品名字在一个数组里面
    listMenu.push_back(temp);

    //QString先评好在操作
    QString priceStr = QString("价格:%1").arg(Price);
    QFont labelFont("Microsoft YaHei", 11);
    temp.numLabel->setFont(labelFont);
    QLabel *priceLabel = new QLabel(priceStr);
    priceLabel->setFont(labelFont);

    layout->addWidget(nameLabel);
    layout->addStretch();          // 弹性空间，让按钮靠右
    layout->addWidget(temp.numLabel);
    layout->addWidget(priceLabel);

    // ② 创建一个 QListWidgetItem 并设置高度
    QListWidgetItem *item = new QListWidgetItem(ui->listWidget);
    item->setSizeHint(QSize(0, 80));   // 行高 50
    item->setData(Qt::UserRole, dishName);   // 把菜名存进 item，删除时能取出来



    //更新一下删除按钮位置
    delete  delMyBtn;
    ui->listWidget->addItem(item);
    ui->listWidget->setItemWidget(item, itemWidget);
    delDishItem();

    //加菜后刷新一次总价
    updateTotalPrice();

}

//想办法固定这个按钮在最后一行
void MainWindow::delDishItem()
{
    // ② 最后添加删除按钮行（在循环外面！）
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

    delMyBtn = new QListWidgetItem(ui->listWidget);
    delMyBtn->setSizeHint(QSize(0, 80));        // 和菜品行一样高

    ui->listWidget->addItem(delMyBtn);
    ui->listWidget->setItemWidget(delMyBtn, itemWidget);

    // 删除按钮功能
    connect(delBtn, &QPushButton::clicked, this, [=]() {
        int row = ui->listWidget->currentRow();     // 获取选中的行
        if (row >= 0 && row < ui->listWidget->count() - 1) {  // 不能删删除按钮自己
            //先只读取菜名，不急着删行
            QString dishName = ui->listWidget->item(row)->data(Qt::UserRole).toString();

            //遍历订单列表，找到这个菜
            for(struct MenuNameNumber &val : listMenu)
            {
                if(val.menuName==dishName)
                {
                    if(val.menuNumber==1)
                    {
                        //数量为1：整份退掉，移除界面与本地记录
                        qDebug() << "数量为1：整份退掉";
                        //数量为1：整份退掉，才移除界面与本地记录
                        delete ui->listWidget->takeItem(row);
                        listMenu.erase(
                            std::remove_if(listMenu.begin(), listMenu.end(),
                                           [=](const MenuNameNumber &item) { return item.menuName == dishName; }),
                            listMenu.end());
                    }
                    else
                    {
                        qDebug() << "数量不是1，应该让数量-1就可以";
                        //数量>1：退一份，数量-1并刷新界面
                        val.menuNumber--;
                        val.numLabel->setText(QString("剩余数量:%1").arg(val.menuNumber));
                    }

                    //通知服务器：退一份这个菜（库存+1）
                    QString msg = QString("CUSTOM_DEL_ORDER|%1\n").arg(dishName);
                    tcpSocket->write(msg.toUtf8());
                    qDebug() << "发送退菜:" << msg;
                    //退菜后刷新一次总价
                    updateTotalPrice();
                    return;
                }
            }
        }
    });
}

//遍历订单列表，计算总价：每道菜 数量 × 单价 累加
void MainWindow::updateTotalPrice()
{
    double total = 0.0;
    for(const struct MenuNameNumber &val : listMenu)
    {
        total += val.menuNumber * val.Price;
    }
    ui->label_allprice->setText(QString("总价：%1元").arg(total));
}

void MainWindow::updateSeatButtons(const QString &seatList)
{
    for(int i = 1; i <= 16; i++)
    {
        QPushButton *btn = findChild<QPushButton*>(QString("pushButton_%1").arg(i));
        if(btn)
        {
            btn->setStyleSheet("");
        }
    }
    if(seatList == "0" || seatList.isEmpty())
    {
        return;
    }
    QStringList seats = seatList.split(",");
    for(const QString &s : seats)
    {
        int seatNum = s.toInt();
        QPushButton *btn = findChild<QPushButton*>(QString("pushButton_%1").arg(seatNum));
        if(btn)
        {
            btn->setStyleSheet("background-color: rgb(0, 0, 0); color: rgb(255, 255, 255);");
        }
    }
}

void MainWindow::mainWindowInit()
{
    //this->setWindowFlags(Qt::FramelessWindowHint); // 设置无边框
    ui->centralwidget->installEventFilter(this);   // 安装事件过滤器

    eInput = new easyInput(this);      //输入法实例化
    eInput->installEventFilter(this);  //安装事件过滤器
    inputFlag = true;
    ui->centralwidget->setFocus();   // 界面初始化时，先把焦点在menu处，否则输入法会先出现
}

void MainWindow::on_pushButton_addmenu_clicked()
{
    // 弹出点餐页面：只创建一次，重复点击复用已有窗口
    if(!m_nowMenu)
        m_nowMenu = new nowMenu(this->tcpSocket, this);
    m_nowMenu->show();
    m_nowMenu->activateWindow();
}

void MainWindow::on_pushButton_last_clicked()
{
    // 结账按钮
    if(currentSeat <= 0)
    {
        EazeMessbox("请先选择一个座位", false, "");
        return;
    }
    if(listMenu.empty())
    {
        EazeMessbox("当前订单还没有菜", false, "");
        return;
    }

    // 拼订单消息：座位号|总价|菜名1:数量1:单价1,菜名2:数量2:单价2
    double total = 0.0;
    QString items;
    for(const struct MenuNameNumber &val : listMenu)
    {
        total += val.menuNumber * val.Price;
        items += QString("%1:%2:%3,").arg(val.menuName).arg(val.menuNumber).arg(val.Price);
    }
    items.chop(1);   // 去掉最后一个逗号

    QString msg = QString("CUSTOM_FINISH_ORDER|%1|%2|%3\n").arg(currentSeat).arg(total).arg(items);
    tcpSocket->write(msg.toUtf8());
    qDebug() << "发送结算订单:" << msg;

    // 清空本地订单列表
    listMenu.clear();
    ui->listWidget->clear();
    delDishItem();        // 重新放回"删除一份选中菜品"按钮
    updateTotalPrice();   // 总价归零
}
