/**
 * @brief WS 网关私信 RPC 协议定义
 * @note WS 网关私信 RPC 协议定义
 */
#ifndef __PROTOCOL_GW_CHAT_H__
#define __PROTOCOL_GW_CHAT_H__

#include <Chen/Rpc/Serializer.hpp>
#include <cstdint>
#include <string>

#define GW_CMD_CHAT_SEND 300 /* 发送私信 */
#define GW_CMD_CHAT_READ 301 /* 标记私信已读 */
#define GW_CMD_PUSH         310 /* 推送给指定用户 */
#define GW_CMD_BROADCAST    311 /* 广播给全部网关连接 */
#define GW_CMD_CLOSE_USER   312 /* 关闭指定用户全部连接 */
#define GW_CMD_CLOSE_DEVICE 313 /* 关闭指定设备连接 */

/**
 * @brief 发送私信请求
 */
struct tagChatSendReq {
    int64_t Uid;            /* 发送者用户ID */
    int64_t ConversationId; /* 会话ID */
    std::string ClientId;   /* 客户端消息序号，用于 ACK 对齐 */
    std::string Text;       /* 消息正文 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagChatSendReq> {
    static void write(ByteArray::ptr ba, const tagChatSendReq& u)
    {
        ba->writeFint64(u.Uid);
        ba->writeFint64(u.ConversationId);
        ba->writeStringVint(u.ClientId);
        ba->writeStringVint(u.Text);
    }

    static void read(ByteArray::ptr ba, tagChatSendReq& u)
    {
        u.Uid = ba->readFint64();
        u.ConversationId = ba->readFint64();
        u.ClientId = ba->readStringVint();
        u.Text = ba->readStringVint();
    }
};

/**
 * @brief 发送私信响应
 */
struct tagChatSendRsp {
    int32_t Code;              /* 错误码，0表示成功 */
    std::string ErrMsg;        /* 错误信息 */
    int64_t ConversationId;    /* 会话ID */
    std::string ClientId;      /* 原样回传的客户端消息序号 */
    int64_t PeerId;            /* 对方用户ID */
    bool RecipientOnline;      /* 对方当前是否在线 */
    int64_t MessageId;         /* 新消息ID */
    std::string MessageText;   /* 消息正文 */
    int64_t MessageCreateTime; /* 消息创建时间（Unix 秒） */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagChatSendRsp> {
    static void write(ByteArray::ptr ba, const tagChatSendRsp& u)
    {
        ba->writeFint32(u.Code);
        ba->writeStringVint(u.ErrMsg);
        ba->writeFint64(u.ConversationId);
        ba->writeStringVint(u.ClientId);
        ba->writeFint64(u.PeerId);
        ba->writeFint8(u.RecipientOnline ? 1 : 0);
        ba->writeFint64(u.MessageId);
        ba->writeStringVint(u.MessageText);
        ba->writeFint64(u.MessageCreateTime);
    }

    static void read(ByteArray::ptr ba, tagChatSendRsp& u)
    {
        u.Code = ba->readFint32();
        u.ErrMsg = ba->readStringVint();
        u.ConversationId = ba->readFint64();
        u.ClientId = ba->readStringVint();
        u.PeerId = ba->readFint64();
        u.RecipientOnline = ba->readFint8() != 0;
        u.MessageId = ba->readFint64();
        u.MessageText = ba->readStringVint();
        u.MessageCreateTime = ba->readFint64();
    }
};

/**
 * @brief 标记私信已读请求
 */
struct tagChatReadReq {
    int64_t Uid;            /* 当前用户ID */
    int64_t ConversationId; /* 会话ID */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagChatReadReq> {
    static void write(ByteArray::ptr ba, const tagChatReadReq& u)
    {
        ba->writeFint64(u.Uid);
        ba->writeFint64(u.ConversationId);
    }

    static void read(ByteArray::ptr ba, tagChatReadReq& u)
    {
        u.Uid = ba->readFint64();
        u.ConversationId = ba->readFint64();
    }
};

/**
 * @brief 标记私信已读响应
 */
struct tagChatReadRsp {
    int32_t Code;           /* 错误码，0表示成功 */
    std::string ErrMsg;     /* 错误信息 */
    int64_t ConversationId; /* 会话ID */
    int64_t PeerId;         /* 对方用户ID */
    bool RecipientOnline;   /* 对方当前是否在线 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagChatReadRsp> {
    static void write(ByteArray::ptr ba, const tagChatReadRsp& u)
    {
        ba->writeFint32(u.Code);
        ba->writeStringVint(u.ErrMsg);
        ba->writeFint64(u.ConversationId);
        ba->writeFint64(u.PeerId);
        ba->writeFint8(u.RecipientOnline ? 1 : 0);
    }

    static void read(ByteArray::ptr ba, tagChatReadRsp& u)
    {
        u.Code = ba->readFint32();
        u.ErrMsg = ba->readStringVint();
        u.ConversationId = ba->readFint64();
        u.PeerId = ba->readFint64();
        u.RecipientOnline = ba->readFint8() != 0;
    }
};

/**
 * @brief 网关推送请求
 */
struct tagPushReq {
    int64_t Uid;         /* 目标用户ID */
    std::string Message; /* 完整下行 JSON 帧 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagPushReq> {
    static void write(ByteArray::ptr ba, const tagPushReq& u)
    {
        ba->writeFint64(u.Uid);
        ba->writeStringVint(u.Message);
    }

    static void read(ByteArray::ptr ba, tagPushReq& u)
    {
        u.Uid = ba->readFint64();
        u.Message = ba->readStringVint();
    }
};

/**
 * @brief 网关广播请求
 */
struct tagBroadcastReq {
    std::string Message; /* 完整下行 JSON 帧 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagBroadcastReq> {
    static void write(ByteArray::ptr ba, const tagBroadcastReq& u) { ba->writeStringVint(u.Message); }

    static void read(ByteArray::ptr ba, tagBroadcastReq& u) { u.Message = ba->readStringVint(); }
};

/**
 * @brief 关闭用户连接请求
 */
struct tagCloseUserReq {
    int64_t Uid;         /* 目标用户ID */
    std::string Message; /* 关闭前发送的 JSON 帧，可为空 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagCloseUserReq> {
    static void write(ByteArray::ptr ba, const tagCloseUserReq& u)
    {
        ba->writeFint64(u.Uid);
        ba->writeStringVint(u.Message);
    }

    static void read(ByteArray::ptr ba, tagCloseUserReq& u)
    {
        u.Uid = ba->readFint64();
        u.Message = ba->readStringVint();
    }
};

/**
 * @brief 关闭设备连接请求
 */
struct tagCloseDeviceReq {
    std::string DeviceId; /* 设备ID（session hash） */
    std::string Message;  /* 关闭前发送的 JSON 帧，可为空 */
};

/**
 * @brief RPC序列化适配器 - 自动生成
 */
template <>
struct chen::rpc::Serialization<tagCloseDeviceReq> {
    static void write(ByteArray::ptr ba, const tagCloseDeviceReq& u)
    {
        ba->writeStringVint(u.DeviceId);
        ba->writeStringVint(u.Message);
    }

    static void read(ByteArray::ptr ba, tagCloseDeviceReq& u)
    {
        u.DeviceId = ba->readStringVint();
        u.Message = ba->readStringVint();
    }
};

#endif // __PROTOCOL_GW_CHAT_H__
