// NScript::CalextestData::Alloc() -- the master-script data factory: new CalextestData (operator new 0x00BFEA1A, 4 bytes) with its compiler-generated default
//   constructor inlined: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0 (the inline CScriptDataBase ctor's own vtable store is dead), then the
//   CalextestData vftable 0x012C2718
// Leaf: ?Alloc@CalextestData@NScript@@SIPAVCScriptDataBase@@XZ
// Retail: Fable.exe @ 0x00CD4A60, 38 bytes (/O2: push esi ; push 4 ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je ; mov ecx,esi ;
//   call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CalextestData@NScript@@SIPAVCScriptDataBase@@XZ (engine/CalextestData.h declares it); sizeof 4 (header assert).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the default ctor compiler-generated (R1_CTOR_FLAGS.tsv, landing beh2). Retail inlines it here; its out-of-line
//   COMDAT is the landed 0x00CD4620 (??0CalextestData@NScript@@QAE@XZ, FableWin name set; this object's copy is pk_all EQ to it);
//   the row leaves FABLE_RETAIL_NSCRIPT_DATA_CTOR undefined so the implicit ctor inlines, as the landed sibling CEmptyData::Alloc 0x00CD4AC0 does.
//   Slots 1 / 2 (OnPersist 0x00CD4640, Init 0x00CD4650) bind after rC1.
#include "engine/CalextestData.h"

CScriptDataBase* FABLE_FASTCALL NScript::CalextestData::Alloc()
{
    return new CalextestData;
}