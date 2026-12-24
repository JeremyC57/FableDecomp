// PlayCombatMultiplierSound(CThing& thing, const map<long, CDefString>& sounds, long multiplier) -- (anonymous namespace) play the sound the combo-multiplier map gives for this multiplier on the thing's sound player, if it has one
// Leaf: ?PlayCombatMultiplierSound@?A0x20a9f019@@YIXAAVCThing@@ABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@J@Z
// Shared header (2026-12-24): the map, its tree and its iterator come from stlport/fable_map.h; that gives the function the name of both PDBs, with the map's full type.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D7640, length 118 bytes (+ int3 padding), `__fastcall` (thing in ecx,
// sounds in edx, multiplier on the stack = `ret 4`). Ego_r.pdb `?PlayCombatMultiplierSound@?A0x95990025@@YIXAAVCThing@@
// ABV?$map@JVCDefString@@...@std@@J@Z` -- a file-local helper of CTCHeroExperience.cpp, called from the landed
// UpdateComboMultiplier 0x006D7F20 and OnComboMultiplierDecrease 0x006D7E70. The manifest label is right.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, CCharString::CCharString() @ 0x0099E4B0,
// GetSoundCriteriaStringFromMap @ 0x006D75C0 (this chunk; its body sits above under `#pragma auto_inline(off)`, as in
// retail's TU), CTCSoundPlayer::PlayAttachedCriteria(const CCharString&, bool, bool, bool, long) @ 0x0066BD00
// (Ego_r.pdb `?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z`), ~CCharString @ 0x0099EAE0.
// Layout: CThing component bitset +0x20 (type 0x10 = CTCSoundPlayer is bit 16 of word 0), interface map +0x44 -- the
// bool GetInterface model of the landed UpdateComboMultiplier 0x006D7F20 (same TU).
// Shape: `if (thing.GetInterface(&player, 0x10)) { CCharString sound; if (GetSoundCriteriaStringFromMap(sounds,
// multiplier, sound)) player->PlayAttachedCriteria(sound, true, false, false, -1); }` -- the lookup key (inside
// GetInterface's own `if`) and the string (inside the caller's) are sibling scopes, so they share the one frame word;
// with HasTC + an unconditional GetTC the string gets a second word (123 bytes).
#include "fable_compiler.h"
class CCharString {
public:
    void* PStringData;
    CCharString();                                          // 0x0099E4B0
    const CCharString& operator=(const CCharString& other);       // 0x0099EFB0
    ~CCharString();                                         // 0x0099EAE0
};

class CDefString;

class CDefStringTable {
public:
    CCharString GetString(long name) const;                // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                    // 0x013CA828

class CDefString {
public:
    long Index;
    CCharString GetString() const { return GDefStringTable.GetString((*this).Index); }
};

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29         // the const lower_bound of _map.h
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE              // retail calls the iterator's operator--, 0x006DA140
#include "stlport/fable_map.h"

namespace {

#pragma auto_inline(off)
bool __fastcall GetSoundCriteriaStringFromMap(const std::map<long, CDefString>& sounds, long multiplier, CCharString& sound)
{
    if (sounds.empty())
        return false;
    std::map<long, CDefString>::const_iterator it = sounds.lower_bound(multiplier);
    if (it == sounds.end())
        --it;
    sound = it->second.GetString();
    return true;
}
#pragma auto_inline(on)

}

class CTCSoundPlayer {
public:
    unsigned long PlayAttachedCriteria(const CCharString& name, bool attach, bool loop, bool b3, long d);   // 0x0066BD00
};

class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing {
public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 bitset of thing-component interface types
    CInterfaceMap m_interfaces;                             // +0x44
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)(it == map->end() || interfaceType < it->first ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};

namespace {

void __fastcall PlayCombatMultiplierSound(CThing& thing, const std::map<long, CDefString>& sounds, long multiplier)
{
    CTCSoundPlayer* player;
    if (thing.GetInterface(&player, 0x10)) {
        CCharString sound;
        if (GetSoundCriteriaStringFromMap(sounds, multiplier, sound))
            player->PlayAttachedCriteria(sound, true, false, false, -1);
    }
}

}

void (__fastcall* g_pPlayCombatMultiplierSound)(CThing&, const std::map<long, CDefString>&, long) = &PlayCombatMultiplierSound;
