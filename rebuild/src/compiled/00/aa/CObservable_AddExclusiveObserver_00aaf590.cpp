// CObservable::AddExclusiveObserver  retail 0x00aaf590
// Leaf: ?SetParentIndex@C3DAnimFileSequenceChunk@@QAEXJ@Z
// __fastcall void(CObservable*, CObserver*)
// mov eax,[esp+4]; mov [ecx+0x30],eax; ret 4

class CObserver;

// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CObservable` replaced by the shared header
//   engine/C3DAnimFileSequenceChunk.h (declaration line 67, opt-in FABLE_RETAIL_BUILDER_INTERSECTION_PASS29); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?AddExclusiveObserver@CObservable@@QAEXPAVCObserver@@@Z. Fields by offset: m_exclusiveObserver -> ParentIndex.
#define FABLE_RETAIL_BUILDER_INTERSECTION_PASS29
#include "engine/C3DAnimFileSequenceChunk.h"

void C3DAnimFileSequenceChunk::SetParentIndex(long obs)
{
    ParentIndex = obs;
}