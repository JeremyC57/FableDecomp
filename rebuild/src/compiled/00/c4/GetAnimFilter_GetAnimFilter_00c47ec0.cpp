// SDecoderMessage::CloseReply: the arguments of one kind of message. Descriptive.
// Leaf: ?CloseReply@SDecoderMessage@@QAEAAPAUCDecoderCloseReplyMailbox@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47EC0.
#include "libpk/CASyncDecoder.h"

CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply()
{
    return m_closeReply;
}
