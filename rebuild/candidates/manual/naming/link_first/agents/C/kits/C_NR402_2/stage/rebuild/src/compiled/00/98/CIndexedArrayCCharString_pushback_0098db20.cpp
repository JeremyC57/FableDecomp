// CIndexedArray<CCharString>::push_back(const CCharString& item) -- record the item's index (the current array size) in the name -> index map, then append the item to the array
// Leaf: ?push_back@?$CIndexedArray@VCCharString@@@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098DB20, length 128 bytes (124 + int3 padding), `ret 4`.
// PDB (Ego_r, donor 0x00AE86A0): ?push_back@?$CIndexedArray@VCCharString@@@@QAEXABVCCharString@@@Z.
// Callees: CCharString copy ctor @ 0x0099EC30 (the pair key, then the appended element), std::map<CCharString,long>::
// insert(const value_type&) @ 0x00431606 (pair<iterator,bool> returned through the hidden pointer, dropped),
// ~CCharString @ 0x0099EAE0 (the pair temporary), std::vector<CCharString>::_M_insert_overflow @ 0x00433530
// (finish, item, __false_type, 1, true).
// Callers: ten sites in CShaderRenderManager (0x0098AFB6.. 0x0098B3D5), e.g. SetPixelShaderConstant @ 0x0098B390.
// Label: the manifest's "CVectorMap_Insert_Morphs" is propagated; the PDB names it CIndexedArray<CCharString>::push_back.
// Layout: PDB Array (CArray<CCharString>) +0x00, IndexMap +0x10 in the debug build; retail STLport vector is 12 bytes, so
// IndexMap is at +0x0C.
// Shape: `IndexMap.insert(pair<const T, long>(item, size()))` -- size() (`sar edi,2`) evaluated before the key copy;
// then STLport vector::push_back inlined (placement-new copy under a null test, `_IsPODType()` __false_type
// temporary homed on the item argument slot in the overflow arm).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace std { template<> void vector<CCharString>::_M_insert_overflow(CCharString*, const CCharString&, const __false_type&, unsigned int, bool); }   // 0x00433530 has its own row
#include "engine/CIndexedArray.h"
template <class T> void CIndexedArray<T>::push_back(const T& item)
{
    IndexMap.insert(std::pair<const T, long>(item, Array.size()));
    Array.push_back(item);
}
template void CIndexedArray<CCharString>::push_back(const CCharString&);
