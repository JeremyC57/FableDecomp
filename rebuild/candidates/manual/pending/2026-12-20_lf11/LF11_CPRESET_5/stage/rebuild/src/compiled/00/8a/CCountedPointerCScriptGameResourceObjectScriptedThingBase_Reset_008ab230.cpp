// CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::Reset(CScriptGameResourceObjectScriptedThingBase* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXPAVCScriptGameResourceObjectScriptedThingBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AB230, oracle length 103 bytes, thiscall `ret 4`.
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x02AC7800 ?Reset@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXPAVCScriptGameResourceObjectScriptedThingBase@@@Z (one PDB set); the
//   retail caller 0x008AB960 binds 0x008AB230 under it (link probe wrong binding: it bound the pick-any copy in 0x008AB960). Was the local count-block
//   stand-in class view CCountedPointer_008aa7e0.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00A9A420 / 0x00695A00. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter
//   ?DeleteData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@SIXPAX@Z (0x008AA7E0) an external; T is only declared.
// ReleaseData (LF11, 2026-12-20): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the pick-any ReleaseData copy this object emits the body of
//   its home row (0x00403750 / 0x007E70E0 define it under the same opt-in): pk_all EQ instead of the default body's NEQ. The leaf is unchanged.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA        // the copy of ReleaseData this object emits is the home row's body (EQ), not the default one
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectScriptedThingBase;

template void CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::Reset(CScriptGameResourceObjectScriptedThingBase* data);
