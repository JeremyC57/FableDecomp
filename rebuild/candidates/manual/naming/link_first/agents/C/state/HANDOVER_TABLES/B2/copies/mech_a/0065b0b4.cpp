#include "fable_compiler.h"
#pragma optimize("s", on)
// CTCVillage::OnKill() -- restart game time if the village had stopped it, then notify the live hero's interface-243 component
// Leaf: ?OnKill@CTCVillage@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x0065B0B4, 142 bytes; size TU (unaligned entry): `optimize("s",on)`.
// Callees: CTCBase::GetWorld() 0x00686A70; CGameTimeManager::SetTimeAsStopped(bool, long*) 0x006BBE30 (the world's +0x1c);
//          CTCBase::GetPlayerManager() 0x00686D40; CPlayerManager::GetCurrentPlayer() 0x00449970; CPlayer::GetPControlledCreature()
//          0x00487DC0; IS_THING_ALIVE<CThing*>(CThing* const&) 0x0043DBD0 (__fastcall); std::bitset<>::test(size_t) const
//          0x00410DE0 (interface 243); CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inlined GetTC); the
//          component's method 0x007E2780 (no arguments; manifest "CXMVPlaybackInfo" ctor label is a propagation, real name
//          unknown).
// Layout: retail CTCVillage = PDB minus 0x8c from Initialised: TimeIsPaused +0x90 (PDB +0x11c), TimeStopIndex +0x9c (PDB
//         +0x128).
// Shape: the world is a named local (GetWorld precedes the argument set-up); the flag is reached through a reference local (`lea eax,[esi+90h]` once); the hero (CThingCreatureBase*) binds
//        IS_THING_ALIVE's const reference through a converted temporary at [ebp-4], later the GetTC key (edi = 243).
class CTCBase;
class CThing;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274>       m_present;                    // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char Dead;                         // +0x91 bit 0 (engine/CThing.h: Dead)
    bool IsDead() const { return (Dead & 1) != 0; }
    bool HasTC(long type) const { return m_present.test(type); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
};
class CThingCreatureBase : public CThing {};
class CThingPlayerCreature : public CThingCreatureBase { };
#include "rebuild_abi.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
#pragma optimize("s", on)

struct CTCInterface243 {                        // the hero's interface-243 component (class name unknown)
    void OnVillageKilled();                     // 0x007E2780
};

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;    // 0x00487DC0
};
class CPlayerManager { public:
    CPlayer& GetMainPlayer();                   // 0x00449970 ?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ (Ego_r / FableWin; NF153: was the stand-in GetCurrentPlayer)
};
class CGameTimeManager { public:
    void SetTimeAsStopped(bool stopped, long& stopIndex);   // 0x006BBE30
};
class CWorld { public:
    unsigned char     _pad[0x1c];
    CGameTimeManager* TimeManager;              // +0x1c
};

// NF486 class port (2026-11-29, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCVillage stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCVillage : public CTCBase {
    unsigned char _pad_0xc[0x90 - 0xc];   // NF486: the derived model's bytes from the end of its bases
 public:
    bool          TimeIsPaused;                 // +0x90
    unsigned char _pad_0x91[0xb];
    long          TimeStopIndex;                // +0x9c
    void OnKill();
};

void CTCVillage::OnKill()
{
    bool& paused = TimeIsPaused;
    if (paused) {
        paused = false;
        CWorld* world = (&GetWorld());
        world->TimeManager->SetTimeAsStopped(false, TimeStopIndex);
    }
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero) && hero->HasTC(243))
        ((CTCInterface243*)hero->GetTC(243))->OnVillageKilled();
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
