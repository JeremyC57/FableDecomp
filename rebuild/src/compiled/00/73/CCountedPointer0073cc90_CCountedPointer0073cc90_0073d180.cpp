// CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::CCountedPointer(NAnimationEntryBodge::CAnimEntryLite* data) -- adopt data: a fresh count block (count 1, the per-type deleter, the object) when data is set
// Leaf: ??0?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@QAE@PAVCAnimEntryLite@NAnimationEntryBodge@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073D180, thiscall `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ;
//   test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset DeleteData 0x0073CC90 ; mov [eax+8],ecx ;
//   mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; ...
// Name (LF6 link-first, 2026-12-19): Ego_r.pdb 0x00752FF0 + FableWin.pdb 0x024C3DD0 ??0?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@QAE@PAVCAnimEntryLite@NAnimationEntryBodge@@@Z;
//   the retail callers bind 0x0073D180 under it (link probe wrong binding: they bound the pick-any copy in 0x00752640). Was a local count-block stand-in.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h constructor, pick-any like every other instance of the template, as
//   the landed LF2_CPTRCTOR_1 rows; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData (0x0073CC90, this kit) an external.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NAnimationEntryBodge { class CAnimEntryLite; }
template CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::CCountedPointer(NAnimationEntryBodge::CAnimEntryLite* data);
