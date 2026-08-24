/**
 * @file TcpClient.cpp
 * @brief TCP客户端通信模块 - 实现
 *
 * 实现ITcpClient接口，封装QTcpSocket的连接、发送、接收功能。
 * 通过信号向上层模块通知连接状态和数据到达事件。
 */

#include "TcpClient.h"
#include <QDebug>

TcpClient::TcpClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
{
    // 连接socket信号到内部处理槽
    connect(m_socket, &QTcpSocket::connected, this, &TcpClient::onSocketConnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &TcpClient::onSocketReadyRead);
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error),
            this, &TcpClient::onSocketError);
}

TcpClient::~TcpClient()
{
    if(m_socket && m_socket->state() != QAbstractSocket::UnconnectedState)
    {
        m_socket->disconnectFromHost();
    }
}

void TcpClient::connectToServer(const QString &host, quint16 port)
{
    log(QString("正在连接服务器 %1:%2").arg(host).arg(port));
    m_socket->connectToHost(host, port);
}

void TcpClient::sendData(const QString &data)
{
    if(!isConnected())
    {
        log("发送失败：未连接到服务器");
        emit errorOccurred("未连接到服务器，无法发送数据");
        return;
    }
    m_socket->write(data.toUtf8());
    log(QString("已发送数据: %1").arg(data.trimmed()));
}

void TcpClient::disconnectFromServer()
{
    if(m_socket)
    {
        m_socket->disconnectFromHost();
        log("已断开服务器连接");
    }
}

QString TcpClient::lastError() const
{
    return m_socket ? m_socket->errorString() : QString();
}

bool TcpClient::isConnected() const
{
    return m_socket && m_socket->state() == QAbstractSocket::ConnectedState;
}

void TcpClient::onSocketConnected()
{
    log("服务器连接成功");
    emit connected();
}

void TcpClient::onSocketReadyRead()
{
    QByteArray data = m_socket->readAll();
    QString msg = QString::fromUtf8(data);
    log(QString("收到数据: %1").arg(msg.trimmed()));
    emit dataReceived(msg);
}

void TcpClient::onSocketError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError)
    QString err = m_socket->errorString();
    log(QString("TCP连接错误: %1").arg(err));
    emit errorOccurred(err);
}

void TcpClient::log(const QString &message)
{
    qDebug() << "[TcpClient]" << message;
}
