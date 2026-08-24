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
#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>
#include <vector>
#include <algorithm>

class nowMenu;   // 前向声明

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void addDishItem(const QString &dishName,double Price);
    void EazeMessbox(QString YouSay, bool IsTip, QString YouTip);
    void delDishItem();
    void updateTotalPrice();
    void updateSeatButtons(const QString &seatList);
    void order();


private slots:
    void onConnectedSlot();
    void onRecvDataSlot();

    void on_pushButton_addmenu_clicked();
    void onErrorSlot();

    void on_pushButton_last_clicked();

private:
    Ui::MainWindow *ui;
    void mainWindowInit();

    QTcpSocket *tcpSocket;

    QListWidgetItem *delMyBtn;

    int currentSeat;   // 当前选择的座位号，-1表示还没选座



    nowMenu *m_nowMenu;   // 点餐弹窗指针（接收服务器消息时转发给它）

    struct MenuNameNumber
    {
        QString menuName;
        int menuNumber;
        double Price;      // 记录这道菜的单价，计算总价用
        QLabel *numLabel;
    };
    std::vector<struct MenuNameNumber> listMenu;

    easyInput *eInput;
    bool   inputFlag;   //是否开启输入法标志位
};


#endif // MAINWINDOW_H
