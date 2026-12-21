// CCountedPointer<CCombatSequenceBase>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the
//   object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCCombatSequenceBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EE3D0, 11 bytes: `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret` -- a static __fastcall member
//   (data in ecx); only its address is used, stored as the count block's DeleteFunc.
// Identity (LF21; was the stand-in free function ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z, shared by six rows): FableWin.pdb (one PDB)
//   ?DeleteData@?$CCountedPointer@VCCombatSequenceBase@@@@SIXPAX@Z, the tracker's pdb_spelling. The six stand-in bodies are byte-identical, so each address takes its name from its own binders:
//   the landed CCountedPointer<CCombatSequenceBase> constructor 0x006EF6F0 binds (bind) this exact spelling here (curbind, current sha) and no other address. Symbol map: CAND only (Dinkumware ?Delete@CIVCountedPointeeBase, not used).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`), explicitly instantiated over the shared class header, as the
//   landed 0x008364B0 / 0x00834A10 do.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "engine/CCombatSequenceBase.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CCombatSequenceBase>::DeleteData(void*);
