// Leaf: ??$__copy@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@H@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@00ABUrandom_access_iterator_tag@0@PAH@Z
// std::__copy<CEntityScriptInfo*, CEntityScriptInfo*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport random-access copy of NThingManager::CEntityRuntimePersistence::CEntityScriptInfo records: assign (last - first) elements forward, return the end of the destination
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052BD10, 91 bytes, `ret 0Ch` (/Gr `__fastcall`: first in ecx, last in edx; result,
//   the tag reference and the null `_Distance*` on the stack).
// Callees: CCharString::operator= 0x0099EFB0, vector<unsigned char>::operator= 0x005295B0 (CArray<unsigned char>'s
//   implicit assignment forwards to it; manifest "std::vector_assign_buffer").
// Callers: 0x00523705 / 0x00523738 (the landed NThingManager::CEntityRuntimePersistence::Clear 0x005236F0), 0x00524181, 0x00524AF2, 0x0052BE3C, 0x0052BFC8, 0x0052C2D4, 0x0052C5AC, 0x0052C666.
// Label correction: catalogued as "_Move<CRegister*,CRegister*>" (propagated); it is STLport `__copy`, the non-const instantiation (vector::erase moves the tail down through it).
//   0x0052B5E0 and 0x0052BD10 are byte-identical bodies (two instantiations, no ICF in retail).
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes in retail): Script +0x00 (CCharString), SaveData +0x04 (CArray<unsigned char>
//   = an STLport vector, PDB 16 / retail 12 bytes), UncompressedSize +0x10, Valid +0x14.
// Shape: STLport 4.x `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first; ++__first; ++__result; }
//   return __result;` -- the 24-byte stride is the 0x2AAAAAAB / `sar edx,2` divide, the count runs down in ebx; the implicit
//   CEntityScriptInfo::operator= calls the two member assignments and copies the long and the bool. An explicit instantiation
//   emits only this function.
// STLport 4.x random-access __copy; the algorithm TU is compiled /Gr, so the template is __fastcall.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template TElement* __fastcall std::__copy<TElement*, TElement*, int>(TElement*, TElement*, TElement*, const std::random_access_iterator_tag&, int*);
