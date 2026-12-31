// std::__push_heap(first, hole, top, value, CKeyPairCompareLess) for pair<pair<long, long>, CEngineTextureDecal> -- STLport 4.6 _heap.c: move the parents down until the value fits
// Leaf: ??$__push_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@HU12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@HHU10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE420, 179 bytes.
// Caller: std::__adjust_heap 0x00BEEA00. Callees: vector<CCompositeBlendDesc>::operator= 0x006CADE0, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, long> TKey;
typedef std::pair<TKey, CEngineTextureDecal> TDecalPair;
typedef CKeyPairCompareLess<TKey, CEngineTextureDecal> TLess;

// Fable.exe keeps value.first.first in one register from the first instruction to the last store (0x00BEE422, 0x00BEE4B0). The shared body
// loads it again in every turn (185 bytes against 179), so this instantiation is written out with that key in a local.
static inline bool KeyLess(const TDecalPair& entry, long key0, const TKey& key)
{
    return entry.first.first < key0 || (!(key0 < entry.first.first) && entry.first.second < key.second);
}

namespace std {
template <> inline void __fastcall __push_heap(TDecalPair* first, int hole, int top, TDecalPair value, TLess)
{
    const long key0 = value.first.first;
    for (int parent = (hole - 1) / 2; hole > top && KeyLess(*(first + parent), key0, value.first); parent = (hole - 1) / 2) {
        *(first + hole) = *(first + parent);
        hole = parent;
    }
    TDecalPair* place = first + hole;
    place->first.second = value.first.second;
    place->first.first = key0;
    place->second = value.second;
}
}
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any specialisation; internal to this TU, never called.
void (__fastcall* const PushDecal)(TDecalPair*, int, int, TDecalPair, TLess) = &std::__push_heap<TDecalPair*, int, TDecalPair, TLess>;
