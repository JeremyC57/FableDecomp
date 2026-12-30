// SDecoderMessage::~SDecoderMessage() -- implicit destructor of the asynchronous decoder's 0x40-byte request record: releases its +0x14 name pointer
// Leaf: ??1SDecoderMessage@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C48740, 8 bytes: `add ecx,14h ; jmp 0x00C167C0` (thiscall tail call).
// Identity: DESCRIPTIVE names (libpk has no PDB or RTTI; recorded in NOTES). The landed PKCStaticQueue<SDecoderMessage>::PKCStaticQueue
//   0x00C48F80 declares and binds this destructor (??1SDecoderMessage@@QAE@XZ, handed to `eh vector constructor iterator` for its
//   record array); the record is the one the landed CASyncDecoderWorker::Run 0x00C47F10 takes from its mailbox, with the
//   request's name, a PKCWideString, at +0x14.
// Shape: a compiler-generated destructor; DestroyMessage below only makes the translation unit emit the implicit ??1,
//   it is not a retail function.
#include "libpk/CASyncDecoder.h"

namespace {
void DestroyMessage(SDecoderMessage* message)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit destructor
{
    message->~SDecoderMessage();
}
}
