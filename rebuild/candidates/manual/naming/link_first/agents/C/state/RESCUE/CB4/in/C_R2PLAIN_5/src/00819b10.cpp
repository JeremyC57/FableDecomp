// std::__push_heap of std::pair<EHeroMorphType, CTextureMorphEntry> -- heap sift-up of hero texture-morph entries by morph type
// Leaf: ??$__push_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819B10, 145 bytes, `ret 0x20`.  No callees.
// Called by the landed __adjust_heap @ 0x0081AA50 (same instantiation; its element model is reused here).
// Element (24 bytes): EHeroMorphType key +0, CTextureMorphEntry +4 (PDB, 20 bytes: MorphType,
// TextureLayer, ReplacingTextureIndex, BankIndex, Blend).  The key is a signed enum
// (`cmp [parent],ebx ; jge`, value.first loaded once into ebx); every move is the implicit 6-dword
// assignment through ebp, and the final drop stores the six value words.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 24-byte pair by
// value and the empty comparator (4 + 0x18 + 4 = 0x20).  Byte twin of 0x0071F710.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
enum EHeroMorphType { HERO_MORPH_NONE = 0 };
enum ECompositeBlendType { COMPOSITE_BLEND_NONE = 0 };

class CTextureMorphEntry { public:
    EHeroMorphType MorphType;                   // +0x00
    long TextureLayer;                          // +0x04
    long ReplacingTextureIndex;                 // +0x08
    long BankIndex;                             // +0x0c
    ECompositeBlendType Blend;                  // +0x10
    CTextureMorphEntry(const CTextureMorphEntry& other) { *this = other; }
};

namespace std { template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
}; }
typedef std::pair<EHeroMorphType, CTextureMorphEntry> TEntry;

template<class K, class V> class CKeyPairCompareLess { public:
    char m_tag;
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> TCompare;

namespace std {
template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It, _Dist, _Dist, _Tp, _Cmp);
template <> void __fastcall __push_heap(TEntry* first, int hole, int top, TEntry value, TCompare comp)
{
    int parent = (hole - 1) / 2;
    while (hole > top && comp(first[parent], value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}
}
