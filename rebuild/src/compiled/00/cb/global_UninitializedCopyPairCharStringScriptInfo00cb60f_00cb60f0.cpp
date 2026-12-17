// std::__uninitialized_copy(std::pair<CCharString, CScriptInfo >* first, std::pair<CCharString, CScriptInfo >* last, std::pair<CCharString, CScriptInfo >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCScriptInfo@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB60F0, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00cb6fd0 (its own std spelling names vector<std::pair<CCharString, CScriptInfo > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<CCharString, CScriptInfo >
//   (K / V from engine/CScriptInfo.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?UninitializedCopy_PairCharStringScriptInfo_00cb60f0@@YIPAUPairCharStringScriptInfo@@PAU1@00ABU__false_type@@@Z; its notes (pre-port, local models):
//   _global::UninitializedCopy_PairCharStringScriptInfo_00cb60f0(pair<CCharString,CScriptInfo>*, pair<..>*, pair<..>*, const __false_type&) -- STLport __uninitialized_copy: placement copy-construct the script registry's (name, script info) pairs
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB60F0, length 106 bytes (+ int3 padding).
//   STLport `__uninitialized_copy(first, last, result, const __false_type&)` (/Gr __fastcall: first in ecx, last in
//   edx, result + the trait reference on the stack, `ret 8`): a pointer-compare loop that placement-copy-constructs each
//   element (`_Construct` = placement new, so the destination gets a null test) and returns the end of the built range.
//   Element: std::pair<CCharString, CScriptInfo> (0x18; Ego_r.pdb CScriptInfo: AllocFunc +0, MasterScriptDataAlloc +4,
//   CCharString Name +8, long ID +0xC, bool MasterScript +0x10). STLport's pair copy constructor is user-defined
//   (`first(p.first), second(p.second)`); the key and Name go through the out-of-line CCharString copy constructor
//   @ 0x0099EC30. The manifest's `_Copy_backward<pair<long,CRegisteredMusicEntry>*>` label is propagated (the layout is
//   the CScriptInfo pair of 0x00CB62F0 in the same TU).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "engine/CScriptInfo.h"
#include "stlport/fable_containers.h"

typedef std::pair<CCharString, CScriptInfo > Elem;
template Elem* __fastcall std::__uninitialized_copy<Elem*, Elem*>(Elem*, Elem*, Elem*, const std::__false_type&);
