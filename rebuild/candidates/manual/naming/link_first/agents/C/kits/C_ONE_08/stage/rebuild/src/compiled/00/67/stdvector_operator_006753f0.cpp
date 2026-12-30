// std::vector::operator=(const vector<CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> >& x) -- STLport copy assignment of the per-body-part texture morph maps: reallocate and copy when x outgrows the capacity, else assign over the live prefix and destroy or copy-construct the rest
// Leaf: ??4?$vector@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@V?$allocator@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006753F0, 272 bytes (255 without padding), thiscall `ret 4`, returns `*this`.
//   Callers: CRandomAppearanceMorph::operator= 0x00675B60 (landed; BodyPartTextureMorphs +0x0C) and 0x00675578.
// Callees (all out of line in this TU): malloc 0x00BFEA0E (allocate), __uninitialized_copy(.., const __false_type&)
//   0x00674CE0 (`__fastcall`), _M_clear 0x00675340 (thiscall: the element destroy loop + free), __copy(.., const
//   random_access_iterator_tag&, int*) 0x00674A40 (`__fastcall`, behind __copy_ptrs(.., __false_type)), _Destroy(first,
//   last) 0x00675310 (`__fastcall`).
// Label correction: the catalog "Vector_Assign_16byte_CFeatDef" -- this is the CArray<CVectorMap<unsigned long,
//   CTextureMorph> > assignment (16-byte retail CVectorMap: vector, empty comparator, sorted flag at +0x0D).
// Shape: STLport 4.6 operator= as the shared headers have it; __copy, _Destroy and _M_clear stay calls.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> CTextureMorphPair;
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> > CTextureMorphMap;
namespace std { template <> vector<CTextureMorphPair>& vector<CTextureMorphPair>::operator=(const vector<CTextureMorphPair>&); }   // out of line in retail, 0x006741E0
template std::vector<CTextureMorphMap>& std::vector<CTextureMorphMap>::operator=(const std::vector<CTextureMorphMap>&);
