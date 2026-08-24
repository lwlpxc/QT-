#ifndef NOWMENU_H
#define NOWMENU_H

#include <QMainWindow>
#include <QLabel>
#include <QListWidgetItem>
#include <QTcpSocket>
#include <QList>

namespace Ui {
class nowMenu;
}

class nowMenu : public QMainWindow
{
    Q_OBJECT

public:
    explicit nowMenu(QTcpSocket *socket, QWidget *parent = nullptr);
    ~nowMenu();

    void addDishItem(const QString &dishName, int Number, double Price);
    void addDishBtn();
    void onServerMessage(const QString &line);  // 接收主窗口转发的服务器消息  

private:
    Ui::nowMenu *ui;
    QTcpSocket *m_socket;          // 与服务器通信的 socket  

    QListWidgetItem *addMyBtn;    // 列表底部的"增加选中菜品"按钮项

    // 菜品显示数据结构
    struct MenuDishInfo
    {
        QString dishName;
        int Number;              // 记录这道菜的当前库存，MENU_UPDATE 时实时同步
        QLabel *numLabel;
        QLabel *priceLabel;
        QListWidgetItem *item;
    };
    QList<MenuDishInfo> menuDishes;
};

#endif // NOWMENU_H
