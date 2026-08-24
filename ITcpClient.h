/**
 * @file ITcpClient.h
 * @brief TCP客户端通信接口
 *
 * 定义TCP通信的核心功能契约，实现依赖倒置原则。
 * 具体实现类（如TcpClient）通过实现此接口提供通信能力，
 * 上层模块通过此接口进行通信，不依赖具体实现。
 *
 * 扩展点：新增通信方式（如UDP、WebSocket）时，
 * 只需实现此接口即可，无需修改上层代码。
 */

#ifndef ITCPCLIENT_H
#define ITCPCLIENT_H

#include <QString>

/**
 * @brief TCP客户端抽象接口
 *
 * 提供连接服务器、发送数据、断开连接等核心通信功能。
 * 上层模块通过此接口与服务器通信，实现松耦合。
 */
class ITcpClient
{
public:
    virtual ~ITcpClient() = default;

    /**
     * @brief 连接到指定服务器
     * @param host 服务器IP地址
     * @param port 服务器端口号
     */
    virtual void connectToServer(const QString &host, quint16 port) = 0;

    /**
     * @brief 发送数据到服务器
     * @param data 待发送的字符串数据
     */
    virtual void sendData(const QString &data) = 0;

    /**
     * @brief 断开与服务器的连接
     */
    virtual void disconnectFromServer() = 0;

    /**
     * @brief 获取最近一次错误描述
     * @return 错误信息字符串
     */
    virtual QString lastError() const = 0;

    /**
     * @brief 检查当前是否已连接
     * @return 已连接返回true，否则返回false
     */
    virtual bool isConnected() const = 0;
};

#endif // ITCPCLIENT_H
