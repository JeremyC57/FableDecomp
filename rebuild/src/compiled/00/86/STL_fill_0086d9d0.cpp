// std::fill(CRandomAppearanceMorph::CBodyPartMesh* first, CRandomAppearanceMorph::CBodyPartMesh* last, const CRandomAppearanceMorph::CBodyPartMesh& value) -- assign one body-part mesh (index, priority, texture-morph map) to every element of a range
// Leaf: ??$fill@PAVCBodyPartMesh@CRandomAppearanceMorph@@V12@@std@@YIXPAVCBodyPartMesh@CRandomAppearanceMorph@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D9D0, 58 bytes, `__fastcall` (first ecx, last edx, value
//   pointer on the stack), `ret 4`.
// Identity: 24-byte stride = {long, long, 16-byte CVectorMap}: the member at +8 is assigned through 0x006741E0,
//   a vector operator= over 12-byte elements (divide by 12), and its +0xd byte (CVectorMap::Dirty) is copied
//   after it. That is Ego_r.pdb CRandomAppearanceMorph::CBodyPartMesh {long MeshIndex; long Priority;
//   CVectorMap<unsigned long, CTextureMorph, CKeyPairCompareLess<...> > TextureMorphs} with the retail 16-byte
//   CVectorMap (std::pair<unsigned long, CTextureMorph{NewTexture, GroupID}> = 12 bytes); the neighbouring
//   GFReadVectorMapMemDump<CRandomAppearanceMorph::CTextureMorph, ...> 0x0086DEB0 and the CVectorMap fill
//   0x0086D980 belong to the same family. The manifest's "CSharerParserOutputToDebugContextMapper::CEntry" is
//   propagated (identical-shape body). One caller, 0x0086E6CC.
// Callees: vector<std::pair<unsigned long, CTextureMorph> >::operator= @ 0x006741E0.
// Shape: STLport fill with the implicit operator= inline: the two longs by register, then CVectorMap's implicit
//   operator= (Data assigned out of line, the empty comparator skipped, Dirty copied); &val.TextureMorphs hoisted.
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
    class CBodyPartMesh {                                // 24 bytes
    public:
        long MeshIndex;                                  // +0x00
        long Priority;                                   // +0x04
        CVectorMap<unsigned long, CTextureMorph, CKeyPairCompareLess<unsigned long, CTextureMorph> > TextureMorphs;   // +0x08
    };
};


template void __fastcall std::fill<CRandomAppearanceMorph::CBodyPartMesh*, CRandomAppearanceMorph::CBodyPartMesh>(
    CRandomAppearanceMorph::CBodyPartMesh*, CRandomAppearanceMorph::CBodyPartMesh*, const CRandomAppearanceMorph::CBodyPartMesh&);
