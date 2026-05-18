#ifndef _MESSAGE_
#define _MESSAGE_

#include <cstdint>
#include <iostream>
#include <cstring>
#include <stdexcept>
#include <algorithm> // 用于 std::min

enum class MessageType : uint8_t{
	UserIdentify = 1,
	UserExit     = 2,
	MessageData  = 3,
	FileData     = 4,
};

// Message headers are aligned by one byte
#pragma pack(push, 1) 
typedef struct MessageHeader {
	uint8_t     startMark = 0xAA;
	MessageType msgType;
	uint32_t    dataLen;
	uint8_t     checksum;
	char        senderId[9];   // id + '\0'
	char        targetId[9];
}MessageHeader;
#pragma pack(pop)

#pragma pack(push, 1) 
typedef struct ChatMessage {
	MessageHeader header;
	char          data[1024];
}CMessage;
#pragma pack(pop)

#pragma pack(push, 1) 
typedef struct FileMessage {
	MessageHeader header;
	char          filename[128];
	char          data[2048];
}FMessage;
#pragma pack(pop)

static_assert(sizeof(MessageHeader) == 1 + 1 + 4 + 1 + 9 + 9, "MessageHeader size mismatch");
static_assert(sizeof(CMessage) == sizeof(MessageHeader) + 1024, "CMessage size mismatch");

//uint8_t calculateChecksum(const CMessage& msg);
CMessage deserializeCMessage(const char* buffer, size_t bufferSize);
void printMessage(const CMessage& msg);

/*lass Message {
public:
	explicit Message(const MsgType type, const string& sender, const string& target, const string& data);
	explicit Message(const MsgHeader& header);
	~Message();

	bool headerCheck();
	uint8_t calculateChecksum();

	void serializate(uint8_t* serialData);
	void deserializate(const vector<char>& buffer);
private:
	MsgHeader m_header;
	string m_data;
};*/

#endif
