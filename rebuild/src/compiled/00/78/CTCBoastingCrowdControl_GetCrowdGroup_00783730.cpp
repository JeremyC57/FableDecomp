// CTCBoastingCrowdControl::GetCrowdGroup(CThing& hero, CTCCreatureGroupBoastingCrowd** out) const -- find the crowd thing recorded for the hero's UID and, when it is alive and has the boasting-crowd creature group component (interface 0x74), return that component
// Leaf: ?GetCrowdGroup@CTCBoastingCrowdControl@@QBE_NAAVCThing@@PAPAVCTCCreatureGroupBoastingCrowd@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00783730, length 142 bytes (+2 int3 padding). `ret 8`.
// Callees: map<unsigned __int64, CIntelligentPointer<CThing>>::find @ 0x00782E90 (node pointer in eax, end = the header word),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined
// GetInterface writing straight through `out`).
// Shape: nested ifs with one shared false return after them (an early `return false` opens its own exit before the
// callee-saved pushes); the null `out` test first; the hero's UID copied into a frame local whose address goes to find (a by-value getter);
// every failure joins one `xor al,al` exit, the success exit is `mov al,1`.
// Layout: PDB CTCBoastingCrowdControl: Active +0xC, HeroCrowdThings +0x10 (STLport map: header pointer, count), node value at
// +0x10 (key) / +0x18 (CIntelligentPointer<CThing>); retail CThing UniqueID +0x18, bitset +0x20 (0x74 = bit 20 of +0x2C),
// interface map +0x44, Dead = bit 0 of +0x91.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
// The map is stlport/fable_map.h's; its const find expands to the tree's member template _M_find<unsigned __int64> 0x00782E90, declared only.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#include "engine/CTCBoastingCrowdControl.h"
typedef std::map<unsigned __int64, CIntelligentPointer<CThing> > CHeroCrowdMap;

bool CTCBoastingCrowdControl::GetCrowdGroup(CThing& hero, CTCCreatureGroupBoastingCrowd** out) const
{
    if (out) {
        CHeroCrowdMap::const_iterator it = HeroCrowdThings.find(hero.GetUniqueID());
        if (it != HeroCrowdThings.end()) {
            CThing* crowd = it->second.Get();
            if (crowd && !crowd->IsDead() && crowd->GetTC(TCI_CREATURE_GROUP_BOASTING_CROWD, out))
                return true;
        }
    }
    return false;
}
