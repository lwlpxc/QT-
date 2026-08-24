/**
 * @file IMessageHandler.h
 * @brief 消息处理接口
 *
 * 定义服务器消息处理的核心功能契约。
 * 每个具体消息处理器实现此接口，处理特定业务领域的消息。
 *
 * 扩展点：新增业务消息类型时，只需实现此接口创建新的处理器，
 * 并注册到消息分发流程中，无需修改现有代码。
 */

#ifndef IMESSAGEHANDLER_H
#define IMESSAGEHANDLER_H

#include <QString>
#include <QStringList>

/**
 * @brief 消息处理器抽象接口
 *
 * 所有消息处理器必须实现此接口。
 * 上层模块通过此接口调用处理器，实现消息处理与业务逻辑的解耦。
 */
class IMessageHandler
{
public:
    virtual ~IMessageHandler() = default;

    /**
     * @brief 处理一条服务器消息
     * @param message 单条消息内容（已去除分隔符）
     * @return true表示消息已被处理，false表示消息不属于此处理器管辖范围
     */
    virtual bool handleMessage(const QString &message) = 0;

    /**
     * @brief 获取此处理器负责的消息命令前缀
     * @return 命令标识字符串列表（如"ORDER_SUCCESS", "SEAT_STATE"）
     */
    virtual QStringList handledCommands() const = 0;
};

#endif // IMESSAGEHANDLER_H
