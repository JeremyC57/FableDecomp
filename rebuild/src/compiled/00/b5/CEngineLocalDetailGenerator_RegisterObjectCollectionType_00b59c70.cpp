// CEngineLocalDetailGenerator::RegisterObjectCollectionType(const CLocalDetailObjectCollectionType& type) -- returns the registered collection type equivalent to `type`, or registers (appends) a new copy of it
// Leaf: ?RegisterObjectCollectionType@CEngineLocalDetailGenerator@@QAEPBVCLocalDetailObjectCollectionType@@ABV2@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?RegisterObjectCollectionType@CEngineLocalDetailGenerator@@QAEPBVCLocalDetailObjectCollectionType@@ABV2@@Z
//   (returns a const pointer), the spelling the landed 0x00BDEDD0 binds here; engine/CEngineLocalDetailGenerator.h declares no such
//   member, so the row-local model is respelled (was ...QAEPAVCLocalDetailObjectCollectionType@@ABV2@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59C70, length 157 bytes (160 with padding).
// Callees: CLocalDetailObjectCollectionType::IsEquivalent(const CLocalDetailObjectCollectionType&) @ 0x00BE2680 (bool),
// operator new @ 0x00BFEA1A (0x54 bytes), CLocalDetailObjectCollectionType::CLocalDetailObjectCollectionType(const
// CLocalDetailObjectCollectionType&) @ 0x00BE26C0, the vector's reallocating insert @ 0x00B59F60 (manifest
// "Vector_InsertMultipleFill_ObjectType").
// Shape: the registered types are a retail vector<T*> {first, last, end} at +0x0C reached through a pointer local (esi);
// the search runs `i < size()` with size = (last - first) >> 2 re-computed per iteration (`sar` + unsigned `jb`) and
// `operator[]` = `*(begin() + i)`; a hit returns the element re-read through the vector. A miss allocates the copy
// (null when the allocation fails, still appended) and push_backs it: room -> placement store at `last` and `last += 4`,
// full -> InsertGrow(last, value, SScalarTag(), 1, true) with the value and the empty tag both homed in the dead
// argument slot. The generator has no PDB header in the tree; it is modelled locally.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#include "engine/CArray.h"
class CLocalDetailObjectCollectionType { public:          // 0x54 bytes
    unsigned char _body[0x54];
    bool IsEquivalent(const CLocalDetailObjectCollectionType& other) const;                // 0x00BE2680
    CLocalDetailObjectCollectionType(const CLocalDetailObjectCollectionType& other);  // 0x00BE26C0
};
class CEngineLocalDetailGenerator { public:
    unsigned char _pad00[0xc];
    CArray<CLocalDetailObjectCollectionType*> m_collectionTypes;   // +0x0C
    const CLocalDetailObjectCollectionType* RegisterObjectCollectionType(const CLocalDetailObjectCollectionType& type);
};

const CLocalDetailObjectCollectionType* CEngineLocalDetailGenerator::RegisterObjectCollectionType(const CLocalDetailObjectCollectionType& type)
{
    for (unsigned long i = 0; i < m_collectionTypes.size(); ++i) {
        if (m_collectionTypes.begin()[i]->IsEquivalent(type))
            return m_collectionTypes.begin()[i];
    }
    CLocalDetailObjectCollectionType* added = new CLocalDetailObjectCollectionType(type);
    m_collectionTypes.push_back(added);
    return added;
}