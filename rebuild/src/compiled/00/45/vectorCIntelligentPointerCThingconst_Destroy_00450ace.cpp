// std::__destroy_aux<CAbilityTrackDef*>(first, last, const __false_type&) -- STLport range destructor: run the virtual destructor of each
//   0x50-byte ability-track def in [first, last)
// Leaf: ??$__destroy_aux@PAVCAbilityTrackDef@@@std@@YIXPAVCAbilityTrackDef@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450ACE, 28 bytes, size-optimised def TU, /Gr `__fastcall` (first in ecx, last in edx, the tag
//   by reference on the stack), `ret 4`: `mov eax,[esi] ; push 0 ; mov ecx,esi ; call [eax] ; add esi,50h` per element.
// Identity (LF21; was the row-local ?vec__Destroy@@YIXPAUElem@@0H@Z): the landed vector<CAbilityTrackDef>::erase 0x0047A452 (compiled from the
//   shared headers) binds this spelling here, and the ~vector<CAbilityTrackDef> 0x00453406 (this kit; FableWin.pdb, placed by
//   ~CHeroStatsDef's StatLevels member) calls it. The stride is sizeof(CAbilityTrackDef) == 0x50 (engine/CAbilityTrackDef.h). Its byte twins
//   0x00450A3C (bound as __destroy_aux<CQuickAccessItemButtonGuiDef*> by the landed 0x0047616E) and 0x00450AEA (landed as the COpinionDeedReactionDef
//   instance) are other 0x50-byte def classes; the callers decide. STLport template instance name: no PDB set holds it, so it is listed in
//   descriptive_names (one-source:caller-binding).
// Shape: the shared stlport/fable_containers.h body in the /Gr __fastcall convention (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL, the landed
//   0x005BBF80 form), explicitly instantiated.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CAbilityTrackDef.h"
#pragma optimize("s", on)

template void __fastcall std::__destroy_aux<CAbilityTrackDef*>(CAbilityTrackDef* first, CAbilityTrackDef* last, const std::__false_type&);
