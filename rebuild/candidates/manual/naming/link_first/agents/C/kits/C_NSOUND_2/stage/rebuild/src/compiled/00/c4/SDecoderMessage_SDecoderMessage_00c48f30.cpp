// SDecoderMessage::SDecoderMessage: an empty message, for the array of the queue. Descriptive.
// Leaf: ??0SDecoderMessage@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C48F30, 28 bytes, __fastcall, returns `this`.
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#include "libpk/CASyncDecoder.h"

SDecoderMessage::SDecoderMessage()
    : m_type(0)
{
}
