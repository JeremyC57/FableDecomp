// SDecoderMessage::ExitReply: the arguments of one kind of message. Descriptive.
// Leaf: ?ExitReply@SDecoderMessage@@QAEAAPAUCDecoderExitReplyMailbox@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47EF0.
#include "libpk/CASyncDecoder.h"

CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply()
{
    return m_exitReply;
}
