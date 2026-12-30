// std::fill(CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> >* first, ...* last, const CVectorMap<...>& value) -- assign one texture-morph vector-map to every element of a range
// Leaf: ??$fill@PAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@V1@@std@@YIXPAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D980, 43 bytes, `__fastcall` (first ecx, last edx, value
//   pointer on the stack), `ret 4`.
// Identity: 16-byte stride; each element is assigned through 0x006741E0 (the vector operator= over 12-byte
//   std::pair<unsigned long, CTextureMorph> elements, also called by the CBodyPartMesh fill 0x0086D9D0) and its
//   +0xd byte (Dirty) copied: the retail 16-byte CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph,
//   CKeyPairCompareLess<...> >, the element of CRandomAppearanceMorph::BodyPartTextureMorphs (Ego_r.pdb
//   CArray<CVectorMap<...> >). The manifest's "pair<CCharString, long>" is propagated. One caller, 0x0086E57A.
// Callees: vector<std::pair<unsigned long, CTextureMorph> >::operator= @ 0x006741E0.
// Shape: STLport fill; CVectorMap's implicit operator= inline (Data out of line, Dirty copied).
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
template <class K, class V> class CKeyPairCompareLess { };
template <class K, class V, class C> class CVectorMap {  // retail 16 bytes
public:
    std::vector<std::pair<K, V> > Data;                  // +0x00
    C                             Compare;               // +0x0c (empty)
    bool                          Dirty;                 // +0x0d
};

class CRandomAppearanceMorph {
public:
    class CTextureMorph {                                // 8 bytes
    public:
        unsigned long NewTexture;
        unsigned long GroupID;
    };
};
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph,
                   CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> > CTextureMorphMap;


template void __fastcall std::fill<CTextureMorphMap*, CTextureMorphMap>(CTextureMorphMap*, CTextureMorphMap*, const CTextureMorphMap&);
