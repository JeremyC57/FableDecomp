// SDecoderMessage::OpenArgs: the arguments of one kind of message. Descriptive.
// Leaf: ?OpenArgs@SDecoderMessage@@QAEAAUSOpenArgs@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47EB0.
#include "libpk/CASyncDecoder.h"

SOpenArgs& SDecoderMessage::OpenArgs()
{
    return m_open;
}
