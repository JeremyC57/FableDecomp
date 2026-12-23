// std::vector::resize(unsigned int new_size) -- STLport vector<CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::resize(n): erase the surplus [begin + n, end) when shrinking, else fill-insert n - size() empty texture-morph maps at the end
// Leaf: ?resize@?$vector@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@V?$allocator@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086EA80, 95 bytes, thiscall on the vector, `ret 4`.
// Identity: FableWin.pdb ?resize@?$vector@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@...@@QAEXI@Z; sole
//   caller CRandomAppearanceMorph::CRandomAppearanceMorph 0x0086C4D0 (landed; `BodyPartTextureMorphs.resize(3)` on the
//   CArray<CVectorMap<unsigned long, CTextureMorph> > at +0xC).
// Callees: vector<CTextureMorphMap>::erase(first, last) 0x0086E0B0, vector<CTextureMorphMap>::_M_fill_insert(pos, n,
//   const T&) 0x0086E4B0 (landed; the inline insert's body).
// Layout: the 16-byte map = STLport vector of (key, CTextureMorph) pairs +0, empty CKeyPairCompareLess +0xC (user
//   constructor: not stored), bool Dirty +0xD (the landed 0x0086C4D0 / 0x00675310 model).
//   The leaf names the exact one-argument symbol (the inline two-argument resize is also emitted as a COMDAT).
// Shape: STLport 4.x `void resize(size_type n) { resize(n, _Tp()); }` with the two-argument
//   `resize(n, const _Tp& x) { if (n < size()) erase(begin() + n, end()); else insert(end(), n - size(), x); }` inline:
//   CVectorMap's default constructor zeroes the vector's three words and Dirty (`mov byte ptr [esp+15h],al`) from one
//   zero register. Retail destroys nothing afterwards although the temporary's vector has a freeing destructor: the
//   retail TU holds the bodies of erase / _M_fill_insert, so VC7.1 sees that the calls never write the temporary and
//   folds its `if (_M_start) free(_M_start)` away. Declaration-only callees make VC7.1 re-test the start word after
//   the call (+13 bytes); the bodies come from stlport/fable_containers.h (out of line), down to the inner vector copy.
// Label correction: catalogued as `vector<std::pair<CCharString...>::resize` (propagated); the element is
//   CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<...> >.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

// Retail expands the pair copy in the inner vector's copy constructor (0x00673E10) and calls it for the maps (0x0086D530): the
// specialization has the text of the general form (like FABLE_RETAIL_STLP_STRING_PAIR_OUTOFLINE).
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> CTextureMorphEntry;
namespace std {
template<> FABLE_FORCEINLINE CTextureMorphEntry* __fastcall __uninitialized_copy(const CTextureMorphEntry* first, const CTextureMorphEntry* last, CTextureMorphEntry* result, const __false_type&) {
    CTextureMorphEntry* cur = result; for (; first != last; ++first, ++cur) _Construct(&*cur, *first); return cur;
}
}
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> CTextureMorphMap;
template void std::vector<CTextureMorphMap>::resize(unsigned int);
