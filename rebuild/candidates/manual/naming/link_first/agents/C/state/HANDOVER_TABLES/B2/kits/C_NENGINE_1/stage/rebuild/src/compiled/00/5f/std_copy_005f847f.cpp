// std::__copy(const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last, CDefPointer<const CHeroAbilityDef>* result, const random_access_iterator_tag&, int*) -- STLport 4.6: counted copy assignment of def pointers (release the old def, add a reference to the new one); returns the advanced result
// Leaf: ??$__copy@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@H@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F847F, 71 bytes, `ret 0Ch` (__fastcall: first in ecx, last in edx; result, the tag reference and the
//   distance pointer on the stack); size TU.
// Name: descriptive, in no PDB. Both live calls (0x005F9FBD, 0x005F9FDB) are the two copy arms of vector<CDefPointer<const CHeroAbilityDef> >::
//   operator= 0x005F9F5A, whose STLport 4.6 text passes const_pointer sources, as in the pair vector's __copy 0x005F8C63.
// The third call is in __copy_ptrs 0x005F8C0A, the out-of-line copy of the same operator='s helper; nothing calls that one.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
#pragma optimize("s", on)
template CDefPointer<const CHeroAbilityDef>* __fastcall std::__copy(const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const std::random_access_iterator_tag&, int*);
