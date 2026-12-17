// std::__uninitialized_copy(const std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >* first, const std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >* last, std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PBU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@PAU12@@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA460, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00cbb020 (its own std spelling names vector<std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >
//   (K / V from engine/CCountedPointer.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?UninitCopy_PairU64ActiveEntityScriptConst_00cba460@@YIPAUSEntityScriptEntry@@PBU1@0PAU1@ABU__false_type@@@Z; its notes (pre-port, local models):
//   _global::UninitCopy_PairU64ActiveEntityScriptConst_00cba460(const SEntityScriptEntry* first, const SEntityScriptEntry* last, SEntityScriptEntry* result, const __false_type&) -- STLport __uninitialized_copy over pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>>: placement-copy each 16-byte entry (add-ref'ing the shared count block), return the advanced result
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBA460, length 62 bytes (+ int3 padding), `ret 8`.
//   Callers: one call @ 0x00CBB067 in the vector copy constructor @ 0x00CBB020 (catalog "CVectorMap_InitializeCopy") of the
//   same vector<pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>>>. The body is byte-identical to the
//   _M_insert_overflow callee 0x00CBA3E0 but survives as a separate instance: the copy constructor instantiates
//   `__uninitialized_copy<const T*, T*>` (const_iterator source), the regrowth path `<T*, T*>`.
//   Callees: none (the element copy is fully inline).
//   Layout (from the landed caller): pair<unsigned __int64 key, CCountedPointer<CActiveEntityScriptBase>> = 16 bytes:
//   key low +0x0, key high +0x4, CCountedPointer {Data +0x8, Info +0xC}; the shared count block keeps its count as word 0.
//   Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` under /Gr (`__fastcall`: first in
//   ecx, last in edx, result + the tag reference on the stack, `ret 8`). The empty test runs before esi is saved
//   (`cmp ecx,edx ; mov eax,[esp+4] ; je`), the placement-new null test guards each element, the four words are copied
//   through esi in member order and the count block is add-ref'd (`test esi,esi ; mov [eax+0Ch],esi ; je ; inc [esi]`).
//   Label correction: none (the catalog `_Uninit_copy<...pair<unsigned __int64,CCountedPointer<CActiveEntityScriptBase>>...>`
//   names the right element type; the body is STLport's `__uninitialized_copy`, not Dinkumware's `_Uninit_copy`).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > Elem;
template Elem* __fastcall std::__uninitialized_copy<const Elem*, Elem*>(const Elem*, const Elem*, Elem*, const std::__false_type&);
