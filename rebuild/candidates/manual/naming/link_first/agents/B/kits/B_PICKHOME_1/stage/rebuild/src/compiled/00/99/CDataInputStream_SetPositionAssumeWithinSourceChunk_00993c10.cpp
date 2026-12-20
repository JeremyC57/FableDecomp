// 00993c10 CDataInputStream::SetPositionAssumeWithinSourceChunk
// Leaf: ?SetPositionAssumeWithinSourceChunk@CDataInputStream@@IAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00993C10, oracle length 39 bytes; Ego_r.pdb / FableWin.pdb
// ?SetPositionAssumeWithinSourceChunk@CDataInputStream@@IAEXK@Z (protected).
// Retail bytes:  mov edx,[esp+4] ; mov eax,[ecx+4] ; push esi ; push edi ; mov edi,[ecx+0Ch] ; mov esi,edx ; sub esi,eax ; add edi,esi ; mov esi,[ecx+14h] ; sub eax,edx ; add esi,eax ; mov [ecx+0Ch],edi ; pop edi ; mov [ecx+14h],esi ; mov [ecx+4],edx ; pop esi ; ret 4
// engine/CDataInputStream.h (PDB): +0x04 StreamPos, +0x0C CurrentSourcePtr, +0x14 SourceChunkBytesRemaining. Seeks within the current
// source chunk: the source pointer moves by the delta, the bytes-remaining count shrinks by it (the two deltas computed separately),
// and the stream position is updated. The body is the header's inline (FABLE_RETAIL_CDATAINPUTSTREAM_CHUNKSEEK), which the stream rows
// emit as pick-any copies; this row emits retail's out-of-line copy through the scaffolding helper (rule-3 home change form (b),
// protected member: explicit-instantiation address-of form).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_CHUNKSEEK
#include "engine/CDataInputStream.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline protected member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef void (CDataInputStream::*SetPositionAssumeWithinSourceChunkPtr)(unsigned long);
template<SetPositionAssumeWithinSourceChunkPtr F> struct CAddressOfSetPositionAssumeWithinSourceChunk { static SetPositionAssumeWithinSourceChunkPtr Get() { return F; } };
template struct CAddressOfSetPositionAssumeWithinSourceChunk<&CDataInputStream::SetPositionAssumeWithinSourceChunk>;
}
