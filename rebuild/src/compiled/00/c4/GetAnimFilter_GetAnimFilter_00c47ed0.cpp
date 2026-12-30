// SDecoderMessage::SeekArgs: the arguments of one kind of message. Descriptive.
// Leaf: ?SeekArgs@SDecoderMessage@@QAEAAUSSeekArgs@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47ED0.
#include "libpk/CASyncDecoder.h"

SSeekArgs& SDecoderMessage::SeekArgs()
{
    return m_seek;
}
