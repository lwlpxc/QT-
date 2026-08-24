/**
 * @file TcpClient.h
 * @brief TCP客户端通信模块 - 具体实现
 *
 * 实现ITcpClient接口，封装QTcpSocket提供TCP通信能力。
 * 通过信号通知上层模块连接状态变化和数据到达。
 *
 * 设计要点：
 * - 继承QObject以支持信号槽机制
 * - 继承ITcpClient以实现接口契约
 * - 上层通过ITcpClient*调用方法，通过信号接收事件通知
 * - 包含错误处理和日志记录
 */

#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include "ITcpClient.h"

class TcpClient : public QObject, public ITcpClient
{
    Q_OBJECT

public:
    explicit TcpClient(QObject *parent = nullptr);
    ~TcpClient() override;

    // ITcpClient接口实现
    void connectToServer(const QString &host, quint16 port) override;
    void sendData(const QString &data) override;
    void disconnectFromServer() override;
    QString lastError() const override;
    bool isConnected() const override;

signals:
    /**
     * @brief 连接服务器成功时发射
     */
    void connected();

    /**
     * @brief 收到服务器数据时发射
     * @param data 接收到的数据（可能包含多条\n分隔的消息）
     */
    void dataReceived(const QString &data);

    /**
     * @brief 连接发生错误时发射
     * @param errorString 错误描述
     */
    void errorOccurred(const QString &errorString);

private slots:
    void onSocketConnected();
    void onSocketReadyRead();
    void onSocketError(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket *m_socket;  // 底层socket

    /**
     * @brief 记录日志
     * @param message 日志消息
     */
    void log(const QString &message);
};

#endif // TCPCLIENT_H
