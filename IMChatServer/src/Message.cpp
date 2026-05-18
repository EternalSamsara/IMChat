#include "../include/Message.h"
#include <cstddef>
#include <arpa/inet.h>

/*uint8_t calculateChecksum(const CMessage& msg) {// 临时保存原始校验和并清零（计算时不参与）
    // 计算需要校验的总字节数 = 头部长度 + 实际数据长度
    uint32_t totalBytes = sizeof(MessageHeader) + msg.header.dataLen;
	const uint8_t* bytePtr = reinterpret_cast<const uint8_t*>(&msg);
    uint8_t sum = 0;

    // 遍历所有需要校验的字节进行累加
    for (uint32_t i = 0; i < totalBytes; ++i) {
        sum += bytePtr[i];
    }

	// 计算补码：checksum = 0x100 - sum (取低8位)
    return static_cast<uint8_t>(0x100 - sum);
}*/

// 计算校验和
uint8_t calculateChecksum(const char* data, size_t length) {
    uint8_t sum = 0;
    for (size_t i = 0; i < length; ++i) {
        sum += static_cast<uint8_t>(data[i]);
    }
    return static_cast<uint8_t>(0x100 - sum);
}

// 验证校验和
bool validateChecksum(const CMessage& msg) {
    // 计算需要校验的总字节数 = 头部长度 + 实际数据长度
    const size_t headerSize = sizeof(MessageHeader);
    const uint32_t totalBytes = headerSize + msg.header.dataLen;

    // 复制消息到临时缓冲区
    char* buffer = new char[totalBytes];
    memcpy(buffer, &msg, totalBytes);
    
    // 临时清零校验和字段
    const size_t checksumOffset = offsetof(MessageHeader, checksum);
    buffer[checksumOffset] = 0;
    
    // 计算校验和
    uint8_t calculatedChecksum = calculateChecksum(buffer, totalBytes);
    
    delete[] buffer;
	
    return calculatedChecksum == msg.header.checksum;
}

CMessage deserializeCMessage(const char* buffer, size_t bufferSize) {
    // 1. 检查缓冲区大小是否足够容纳消息头
    const size_t headerSize = sizeof(MessageHeader);
    if (bufferSize < headerSize) {
        throw std::runtime_error("Buffer too small for message header");
    }
	std::cout << headerSize << std::endl;
    
    // 2. 拷贝消息头
    CMessage msg;
    memcpy(&msg, buffer, headerSize);
	printf("startMark: %02X\n", msg.header.startMark);
	printf("msgType: %d\n", static_cast<int>(msg.header.msgType));
	printf("dataLen: %d\n", msg.header.dataLen); // 注意：这里还是网络字节序，需要转换
	// 打印senderId和targetId时，确保以0结尾（或者使用%.9s）
	printf("senderId: %.9s\n", msg.header.senderId);
	printf("targetId: %.9s\n", msg.header.targetId);
    
    // 3. 检查起始标记
    if (msg.header.startMark != 0xAA) {
        throw std::runtime_error("Invalid start mark in message header");
    }
    
    // 4. 检查数据长度是否合理
    const uint32_t maxDataSize = sizeof(msg.data);
    //msg.header.dataLen = ntohl(msg.header.dataLen);
    if (msg.header.dataLen > maxDataSize) {
        throw std::runtime_error("Data length exceeds maximum allowed size");
    }
    
    // 5. 检查缓冲区是否包含完整数据
    const size_t totalMessageSize = headerSize + msg.header.dataLen;
    if (bufferSize < totalMessageSize) {
        throw std::runtime_error("Buffer too small for complete message");
    }
    
    // 6. 拷贝数据部分
    if (msg.header.dataLen > 0) {
        memcpy(msg.data, buffer + headerSize, msg.header.dataLen);
    }
    
    // 7. 验证校验和
    if (!validateChecksum(msg)) {
        throw std::runtime_error("Checksum validation failed");
    }
    
    return msg;
}

// 打印消息内容
void printMessage(const CMessage& msg) {
    std::cout << "Message Type: ";
    switch (msg.header.msgType) {
        case MessageType::UserIdentify: std::cout << "UserIdentify"; break;
        case MessageType::UserExit:     std::cout << "UserExit";     break;
        case MessageType::MessageData:  std::cout << "MessageData";  break;
        case MessageType::FileData:     std::cout << "FileData";     break;
        default:                       std::cout << "Unknown(" << static_cast<int>(msg.header.msgType) << ")";
    }
    std::cout << "\nData Length: " << msg.header.dataLen;
    std::cout << "\nSender ID: " << msg.header.senderId;
    std::cout << "\nTarget ID: " << msg.header.targetId;
    
    if (msg.header.dataLen > 0) {
        std::cout << "\nData: ";
        if (msg.header.msgType == MessageType::MessageData) {
            // 安全打印文本数据
            for (uint32_t i = 0; i < msg.header.dataLen; ++i) {
                if (msg.data[i] == '\0') break;
                std::cout << msg.data[i];
            }
        } else {
            // 对于文件数据等，只显示前16个字节
            const uint32_t printLen = std::min(msg.header.dataLen, 16u);
            for (uint32_t i = 0; i < printLen; ++i) {
                printf("%02X ", static_cast<uint8_t>(msg.data[i]));
            }
            if (msg.header.dataLen > printLen) std::cout << "...";
        }
    }
    std::cout << "\n\n";
}