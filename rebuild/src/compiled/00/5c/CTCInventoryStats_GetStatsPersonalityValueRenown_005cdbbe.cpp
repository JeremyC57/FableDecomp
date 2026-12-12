// CTCInventoryStats::GetStatsPersonalityValueRenown() -- the hero's renown as a fraction: the owner thing's CTCHeroStats RenownLevel over RenownMaxLevel, 0 when the thing has no hero stats or the maximum is 0
// Grade: RELOCATION_MATCH (near-miss retry agent901) -- a same-TU read-only noinline LowerBound body (0x0040F020, the escaping callee) frees the key word for the fidiv divisor spill
// Leaf: ?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x005CDBBE, 94 bytes, __fastcall `ret`, float in st0. Ego_r.pdb
// `?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ`. Caller: CTCVillage::OnCreate 0x00659221 (on the player
// character's interface 0x14, scaled by the village def's renown factor).
// Callees: std::bitset::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (the
// inlined CThing::GetInterface for interface 4 = CTCHeroStats; the find result is not null-checked before ->second).
// Layout: retail CTCHeroStats RenownLevel +0x70, RenownMaxLevel +0x74 (engine/CTCHeroStats.h is the PDB layout, +0x78/+0x7C;
// the landed CTCHeroStats rows use +0x70); CThing interface bits +0x20, interface map +0x44 (landed GetInterface model).
// Shape: frame-pointer size TU; the result local is assigned on two paths, so its 0.0f is stored up front (`fldz ; fstp`)
// and reloaded on every miss while the hit keeps `fild level ; fidiv max` in st0 (the max spilled into the dead
// lookup-key slot as a compiler temporary); returning the quotient directly folds the 0.0f into a constant load (92v94),
// and a named `maxLevel` local takes a third frame word (95v94).
// Label: the catalog's ETCInterface_CalculateRatio is this method.
// Layout (supersedes any local-model note above): engine/CTCHeroStats.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "fable_compiler.h"
#define CTCHeroStats CTCHeroStatsDonor
#include "engine/CTCHeroStats.h"
#undef CTCHeroStats
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
class CTCHeroStats : public CTCHeroStatsDonor {
                                    // interface type 4 (retail offsets)
public:
};
class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
namespace std {                                                       // STLport 4.6 <bitset>: _Base_bitset<9> words + bitset<274>
template <unsigned int _Nb> class bitset { public:
    // the row lays the 9 words (36 bytes) out itself: the stand-in was an empty class
    bool test(unsigned int __pos) const;                            // 0x00410DE0 ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
};
}
// LowerBound @ 0x0040F020: a same-TU read-only stand-in (GOTCHAS 665, the escaping callee) -- with its body visible the
// key word is dead after the call and VC7.1 reuses it for the fidiv divisor spill as retail.
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
#pragma optimize("ty", on)   // the /O2 body of 0x0040F020 / 0x004365B0 (60 bytes), not this size-mode TU's
inline __declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* lo = _M_start;
    int len = _M_finish - _M_start;
    while (len > 0) {
        int half = len / 2;
        value_type* middle = lo + half;
        if (middle->first < key) {
            lo = middle + 1;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return lo;
}
#pragma optimize("", on)
#pragma optimize("s", on)
#pragma auto_inline(on)
class CThing { public:
    unsigned char _pad00[0x20]; std::bitset<274> present; unsigned char _pad21[0x23]; CInterfaceMap interfaces;
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long kind) {
        if (present.test(kind)) {
            ETCInterfaceType key = (ETCInterfaceType)kind; CInterfaceMap* map = &interfaces; CInterfaceMap::value_type* it = map->LowerBound(key);
            if (it == map->_M_finish || kind < it->first) it = map->_M_finish;
            *out = (T*)it->second; return true;
        }
        return false;
    }
};
class CTCInventoryStats {
public:
    void*   __vftable;                                  // +0x00 (CTCBase)
    CThing* ParentThing;                                // +0x04
    float GetStatsPersonalityValueRenown();
};
float CTCInventoryStats::GetStatsPersonalityValueRenown()
{
    float value = 0.0f;
    CTCHeroStats* stats;
    if (ParentThing->GetInterface(&stats, 4) && stats && stats->RenownMaxLevel)
        value = (float)stats->RenownLevel / stats->RenownMaxLevel;
    return value;
}