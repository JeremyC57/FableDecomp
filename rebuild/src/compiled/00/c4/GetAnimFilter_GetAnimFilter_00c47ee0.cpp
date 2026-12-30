// SDecoderMessage::ReadArgs: the arguments of one kind of message. Descriptive.
// Leaf: ?ReadArgs@SDecoderMessage@@QAEAAUSReadArgs@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47EE0.
#include "libpk/CASyncDecoder.h"

SReadArgs& SDecoderMessage::ReadArgs()
{
    return m_read;
}
