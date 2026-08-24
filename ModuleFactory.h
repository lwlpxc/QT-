/**
 * @file ModuleFactory.h
 * @brief 模块工厂 - 可配置的模块加载机制
 *
 * 负责创建和组装所有功能模块，实现模块创建与使用的解耦。
 * 通过工厂模式集中管理对象创建，便于切换实现和扩展功能。
 *
 * 设计要点：
 * - 所有模块通过工厂创建，上层代码不直接new具体类
 * - 修改工厂方法即可切换实现（如测试时替换为Mock实现）
 * - 服务器连接参数通过ServerConfig配置，支持动态调整
 * - 新增模块类型时，在工厂中添加对应的创建方法
 *
 * 扩展点：新增通信方式或业务模块时，修改工厂创建逻辑即可，
 * 上层代码通过ITcpClient等接口调用，无需改动。
 */

#ifndef MODULEFACTORY_H
#define MODULEFACTORY_H

#include <QObject>
#include <QString>

class ITcpClient;
class TcpClient;
class OrderManager;
class MenuManager;
class OrderMessageHandler;
class MenuMessageHandler;
class MainWindowSlotHandler;
class NowMenuSlotHandler;
class QListWidget;
class QLabel;

/**
 * @brief 服务器连接配置
 *
 * 封装TCP连接参数，支持配置化管理。
 */
struct ServerConfig
{
    QString host;     // 服务器IP地址
    quint16 port;     // 服务器端口号

    // 默认配置
    ServerConfig() : host("192.168.61.143"), port(8888) {}
};

/**
 * @brief 模块工厂
 *
 * 集中创建所有功能模块，提供可配置的模块加载机制。
 * 上层代码通过工厂获取模块实例，不直接依赖具体实现。
 */
class ModuleFactory
{
public:
    /**
     * @brief 创建TCP客户端模块
     * @param parent 父对象
     * @return TCP客户端实例（ITcpClient接口）
     */
    static ITcpClient* createTcpClient(QObject *parent = nullptr);

    /**
     * @brief 创建订单管理器模块
     * @param tcpClient TCP通信接口
     * @param listWidget 订单列表控件
     * @param priceLabel 总价标签
     * @param parent 父对象
     * @return 订单管理器实例
     */
    static OrderManager* createOrderManager(ITcpClient *tcpClient,
                                             QListWidget *listWidget,
                                             QLabel *priceLabel,
                                             QObject *parent = nullptr);

    /**
     * @brief 创建菜单管理器模块
     * @param tcpClient TCP通信接口
     * @param listWidget 菜单列表控件
     * @param parent 父对象
     * @return 菜单管理器实例
     */
    static MenuManager* createMenuManager(ITcpClient *tcpClient,
                                           QListWidget *listWidget,
                                           QObject *parent = nullptr);

    /**
     * @brief 创建订单消息处理器
     * @param orderManager 订单管理器
     * @param parent 父对象
     * @return 订单消息处理器实例
     */
    static OrderMessageHandler* createOrderMessageHandler(OrderManager *orderManager,
                                                           QObject *parent = nullptr);

    /**
     * @brief 创建菜单消息处理器
     * @param menuManager 菜单管理器
     * @param parent 父对象
     * @return 菜单消息处理器实例
     */
    static MenuMessageHandler* createMenuMessageHandler(MenuManager *menuManager,
                                                         QObject *parent = nullptr);

    /**
     * @brief 创建主窗口按钮处理器
     * @param tcpClient TCP通信接口
     * @param orderManager 订单管理器
     * @param seatLabel 座位号标签
     * @param parent 父对象
     * @return 主窗口按钮处理器实例
     */
    static MainWindowSlotHandler* createMainWindowSlotHandler(ITcpClient *tcpClient,
                                                                OrderManager *orderManager,
                                                                QLabel *seatLabel,
                                                                QObject *parent = nullptr);

    /**
     * @brief 创建菜单窗口按钮处理器
     * @param tcpClient TCP通信接口
     * @param parent 父对象
     * @return 菜单窗口按钮处理器实例
     */
    static NowMenuSlotHandler* createNowMenuSlotHandler(ITcpClient *tcpClient,
                                                         QObject *parent = nullptr);

    /**
     * @brief 获取服务器配置（可修改后用于连接）
     * @return 服务器配置引用
     */
    static ServerConfig& serverConfig();
};

#endif // MODULEFACTORY_H
