#define FABLE_RETAIL_STLP_MAP
// CTCQuestCard::IsActivatable() const -- a quest card can be activated unless one of its def's prerequisites is a renown level the living hero has not reached
// Leaf: ?IsActivatable@CTCQuestCard@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702810, 213 bytes, plain `ret`.
// Label correction: catalog "CViewBase_FindParticleMorph" is propagated; callers are CQuestManager::ActivateFeatCard
//   0x004B1590 / ActivateQuestCard 0x004B4AA0 on the interface-0x6C component (CTCQuestCard::GetInterfaceType 0x007029F0
//   returns 0x6C), and Ego_r.pdb's `?IsActivatable@CTCQuestCard@@QBE_NXZ` is the only bool() const member that fits.
// Callees: CTCBase::GetPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::GetPControlledCreature
//   0x00487DC0, CVectorMap LowerBound (const) 0x004365B0.
// Layout: CTCQuestCard PDef +0x0C; CQuestCardDef Prerequisites (map<EQuestCardPrerequisite,long>) at retail +0x5C
//   (PDB +0x60, its 16-byte vector is 12 here); interface 4 = CTCHeroStats (GetInterfaceType returns 4), RenownLevel at
//   retail +0x70 (PDB +0x78: the 16-byte map and vector are 12 each); CThing Dead +0x91 bit 0.
// Shape: a const_iterator for loop re-reading `PDef->Prerequisites.end()`, the STLport increment as a static
//   `_Rb_global<bool>::_M_increment(node)`, the hero fetched per renown prerequisite, the stats pointer `= 0` then
//   the inline GetInterface (jump-threaded when the bit is clear).
// Layout (supersedes any local-model note above): engine/CTCHeroStats.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "fable_compiler.h"
#define CTCHeroStats CTCHeroStatsDonor
#include "engine/CTCHeroStats.h"
#undef CTCHeroStats
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
enum EQuestCardPrerequisite { QUEST_CARD_PREREQUISITE_RENOWN_LEVEL = 0 };


class CTCBase;
class CPlayerManager;

class CQuestCardDef {                                     // Ego_r.pdb (124 bytes); retail vector 12 bytes, so the map is at +0x5c
public:
    unsigned char _pad00[0x5c];
    std::map<EQuestCardPrerequisite, long> Prerequisites; // +0x5c
};

template<class T> class CDefPointer {
public:
    T* Object;
    T* operator->() const { return Object; }
};

class CTCHeroStats : public CTCHeroStatsDonor {
                                      // Ego_r.pdb CTCHeroStats; retail RenownLevel +0x70 (PDB +0x78)
public:
};

#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThingComponentMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long PresentInterfaces[9];                   // +0x20 bitset of interface types
    CThingComponentMap Interfaces;                             // +0x44
    unsigned char _pad54[0x91 - 0x54];
    unsigned char Dead : 1;                               // +0x91 bit 0
    template<class T> FABLE_FORCEINLINE bool GetInterface(long type, const T** out) const
    {
        if (PresentInterfaces[type >> 5] & (1UL << (type & 31))) {
            ETCInterfaceType key=(ETCInterfaceType)type;
            const CThingComponentMap* map = &Interfaces;
            CThingComponentMap::const_iterator it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (const T*)it->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { };

class CPlayer {
public:
    CThingPlayerCreature* GetPControlledCreature() const;                      // 0x00487DC0
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCBase {                                      // CTCBase: vtable +0x00, ParentThing +0x04, +0x08
public:
    void* _vtable;                                        // +0x00
    CThing* ParentThing;                                  // +0x04
    long _base08;                                         // +0x08
protected:
    const CPlayerManager& PeekPlayerManager() const;   // 0x00686D50
};

class CTCQuestCard : public CTCBase {                // Ego_r.pdb CTCQuestCard (52 bytes)
public:
    CDefPointer<const CQuestCardDef> PDef;                // +0x0c
    bool IsActivatable() const;
};

bool CTCQuestCard::IsActivatable() const
{
    if (PDef.Object) {
        for (std::map<EQuestCardPrerequisite, long>::const_iterator it = PDef->Prerequisites.begin(); it != PDef->Prerequisites.end(); ++it) {
            if (it->first == QUEST_CARD_PREREQUISITE_RENOWN_LEVEL) {
                CThing* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
                if (hero && !hero->Dead) {
                    const CTCHeroStats* stats = 0;
                    hero->GetInterface(TCI_HERO_STATS, &stats);
                    if (stats && stats->RenownLevel < it->second)
                        return false;
                }
            }
        }
    }
    return true;
}