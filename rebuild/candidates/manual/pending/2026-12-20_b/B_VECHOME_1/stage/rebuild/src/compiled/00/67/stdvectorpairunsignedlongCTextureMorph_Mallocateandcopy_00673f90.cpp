// std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::_M_allocate_and_copy(n, first, last) -- STLport: a block for n elements that holds copies of [first, last)
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@@?$vector@U?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$allocator@U?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@@2@@std@@IAEPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@1@IPBU21@0@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00673F90, 86 bytes, thiscall, `ret 0Ch`.
// Identity: STLport 4.6 stl/_vector.h, the member template with const pair* iterators; called by the same vector's operator= 0x006741E0.
//   The vector is CVectorMap<unsigned long, CTextureMorph>'s (Ego_r.pdb); the pair has 12 bytes.
// Text: the shared STLport and CRandomAppearanceMorph headers, /Gr as its callers. Retail expands __uninitialized_copy here; without
//   the flag VC7.1 calls it out of line (60 bytes).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CRandomAppearanceMorph.h"

typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> CValue;
template CValue* std::vector<CValue>::_M_allocate_and_copy<const CValue*>(unsigned int, const CValue*, const CValue*);
