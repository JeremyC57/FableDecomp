// SOpenArgs::~SOpenArgs() -- implicit destructor of the decoder's open-request arguments: releases their +0x10 name pointer
// Leaf: ??1SOpenArgs@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47EA0, 8 bytes: `add ecx,10h ; jmp 0x00C167C0` (thiscall tail call).
// Identity: DESCRIPTIVE names (libpk has no PDB or RTTI; recorded in NOTES). Its one reference is the EH unwind funclet 0x01215920
//   (`lea ecx,[ebp-94h] ; jmp 0x00C47EA0`), state 2 of FuncInfo 0x0136FC80, whose handler 0x01215939 is pushed by the landed
//   CASyncDecoderWorker::Run 0x00C47F10: state 2 there is the open request copied out of the request. The member is the name at +0x10, a
//   PKCWideString, whose destructor is 0x00C167C0.
// Shape: a compiler-generated destructor; DestroyArgs below only makes the translation unit emit the implicit ??1, it is
//   not a retail function.
#include "libpk/CASyncDecoder.h"

namespace {
void DestroyArgs(SOpenArgs* args)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit destructor
{
    args->~SOpenArgs();
}
}
