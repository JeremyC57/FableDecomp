// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Leaf: ?ClearSoundEffects@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad1[0x23] removed.
#include "fable_compiler.h"
#pragma optimize("s", on)
// NPlayerGui::CDrawQuickAccessIcons::ClearSoundEffects() -- stop the charging sound on the hero's sound component (interface 0x10) and forget its ID
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064B668, length 114 bytes.
// Callees: CPlayerManager::GetMainPlayer() @ 0x00449970 and CPlayer::GetPControlledCreature() @ 0x00487DC0 (manifest labels on both are
// propagated junk), IS_THING_ALIVE<CThing*>(CThing* const&) @ 0x0043DBD0 (`__fastcall`, by reference), std::bitset::test @ 0x00410DE0
// and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (the inlined GetInterface, as the landed 0x007BEA08 family),
// the component's CTCSoundPlayer::ReleaseAttachedLoopingSound(unsigned long) @ 0x0066AD90 (manifest "CGameScriptThing::SetToKillOnLevelUnload" is propagated).
// Layout: CDrawBase PlayerManager +8; CDrawQuickAccessIcons ChargingSoundID +0x28 (PDB +0x2c); CThing interface bitset +0x20,
// interface map +0x44.
// Shape: frame-pointer size TU; the sound ID test is `> 0` on an unsigned (`jbe`); the hero is a creature pointer kept in esi, and
// IS_THING_ALIVE<CThing*> binds its reference to a converted CThing* TEMPORARY in the frame slot (binding the local itself forces
// it to memory and re-reads it), which the interface key temporary then reuses; the presence test is a plain inline over the
// out-of-line bitset::test and the lookup a `__forceinline` template RETURNING the component, so it is loaded straight into ecx
// for the call (the out-pointer GetInterface form goes through eax); the ID is cleared with `and [edi+28h],0`.
class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    std::bitset<274> m_present;                       // +0x20
    CInterfaceMap m_interfaces;                    // +0x44
    unsigned char _pad54[0x3d];
    unsigned char Dead;                         // +0x91 bit 0 (engine/CThing.h: Dead)
    bool IsDead() const { return (Dead & 1) != 0; }
    bool HasInterface(long type) { return m_present.test(type); }
    template <class T> FABLE_FORCEINLINE T* GetInterfaceUnchecked(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        if (it == map->end() || type < it->first)
            it = map->end();
        return (T*)it->second;
    }
};


class CThingCreatureBase : public CThing { public: };
class CThingPlayerCreature : public CThingCreatureBase { };
#include "rebuild_abi.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
#pragma optimize("s", on)

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;       // 0x00487DC0
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

// Binder respelling (agentFAM13, queue land1011dt): interface 0x10 is CTCSoundPlayer (engine/CTCSoundPlayer.h, was the stand-in
//   CTCSound); 0x0066AD90 is ?ReleaseAttachedLoopingSound@CTCSoundPlayer@@QAEXK@Z (Ego_r.pdb / FableWin.pdb; was spelled StopSound).
#define FABLE_RETAIL_CTCSOUNDPLAYER_RELEASELOOPINGSOUND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CTCSoundPlayer.h"

enum { TC_SOUND = 0x10 };

namespace NPlayerGui {

class CDrawQuickAccessIcons { public:
    void*           _vtable;                       // +0x00
    void*           PlayerGui;                     // +0x04
    CPlayerManager* PlayerManager;                 // +0x08
    unsigned char   _base0c[0x28 - 0x0c];          // World .. PrimitiveHandles
    unsigned long   ChargingSoundID;               // +0x28
    void ClearSoundEffects();
};

void CDrawQuickAccessIcons::ClearSoundEffects()
{
    if (ChargingSoundID > 0) {
        CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE(hero)) {
            if (hero->HasInterface(TC_SOUND)) {
                hero->GetInterfaceUnchecked<CTCSoundPlayer>(TC_SOUND)->ReleaseAttachedLoopingSound(ChargingSoundID);
                ChargingSoundID = 0;
            }
        }
    }
}

}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
