// std::__uninitialized_copy(const std::pair<EBodyLocation, CWoundMorphs::CEntry >* first, const std::pair<EBodyLocation, CWoundMorphs::CEntry >* last, std::pair<EBodyLocation, CWoundMorphs::CEntry >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PBU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@PAU12@@std@@YIPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00673D30, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00674520 (its own std spelling names vector<std::pair<EBodyLocation, CWoundMorphs::CEntry > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<EBodyLocation, CWoundMorphs::CEntry >
//   (K / V from engine/CWoundMorphs.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?__uninitialized_copy@std@@YIPAU?$pair@JUCEntry@FableCopy_00673d30@@@FableCopy_00673d30@@PBU23@0PAU23@ABU__false_type@@@Z; its notes (pre-port, local models):
//   std::__uninitialized_copy(const pair<long,CEntry>* first, const pair<long,CEntry>* last, pair<long,CEntry>* result, const __false_type&) -- copy-construct a range of 0x2C-byte (long key, 40-byte POD entry) pairs into raw storage and return the end
//   Flags: /Gr
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00673d30, 57 bytes (`ret 8`).
//   Identity: the catalog label `_Cons_val<allocator<CAppearanceModifierGraphics::CEntry>,..>` names
//   only the inlined construct step; the body is STLport's
//   `__uninitialized_copy(first, last, result, __false_type)` (first/last in ecx/edx, result and the
//   empty tag on the stack, returns the advanced result in eax).  Callers 0x006740B9.. are the vector
//   insert/reallocation paths.
//   Element: 0x2C bytes = long key +0 and a 40-byte POD +4 copied as one `rep movsd` of 10 dwords.
//   Ego_r.pdb has exactly one 40-byte CEntry (EBodyLocation Location, then texture/bump indices,
//   durations and float PermanentScarStrength): a POD of ten dwords, modelled here as that record.
//   Shape: `cmp ebx,edx ; je` guards a bottom-tested loop; `lea ebp,[ebx+4]` strength-reduces
//   &first->second; the placement new null-tests the destination; STLport's explicit pair copy
//   constructor copies the key by register and the POD second by `rep movsd`.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "engine/CWoundMorphs.h"
#include "stlport/fable_containers.h"

typedef std::pair<EBodyLocation, CWoundMorphs::CEntry > Elem;
template Elem* __fastcall std::__uninitialized_copy<const Elem*, Elem*>(const Elem*, const Elem*, Elem*, const std::__false_type&);
