// SDecoderMessage::operator=(const SDecoderMessage& other) -- assignment of the decoder's 0x40-byte message, member by member (the type, the open arguments with the name, the replies, the seek and the read arguments)
// Leaf: ??4SDecoderMessage@@QAEAAU0@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49100, length 117 bytes (128 with padding).
// Callees: PKCWideString::operator= @ 0x00C16950 (the member at +0x14).
// Label: the manifest's "CEnginePrimitive2DText::operator=" is propagated. The only caller is the queue push @ 0x00C49010,
// whose overflow message names "libpk\PKCStaticQueue.h" ("This queue is full!") and which stores into slot
// `tail * 0x40` of the ring; the name of the message is descriptive.
// Shape: the memberwise copy written out in the body (VC7.1 out-lines a record whose member has its own assignment): plain
// words as dword moves, the reader parameters and the seek arguments as nested POD records (`lea` both sides + moves), the
// 8-byte PKCWideString through its operator=; returns *this.
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"

SDecoderMessage& SDecoderMessage::operator=(const SDecoderMessage& other)
{
    m_type = other.m_type;
    m_open = other.m_open;
    m_closeReply = other.m_closeReply;
    m_seek = other.m_seek;
    m_read = other.m_read;
    m_exitReply = other.m_exitReply;
    return *this;
}
