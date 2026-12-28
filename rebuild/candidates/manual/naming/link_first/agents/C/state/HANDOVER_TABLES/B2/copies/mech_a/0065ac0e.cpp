#include "fable_compiler.h"
#pragma optimize("s", on)
// CTCVillage::BuildingContainsPlayer(CThing* building) -- true when the live hero's building-location component (interface 117) says the hero is inside this building
// Leaf: ?BuildingContainsPlayer@CTCVillage@@AAE_NPAVCThingBuilding@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x0065AC0E, 117 bytes (`ret 4`); size TU (unaligned entry): `optimize("s",on)`.
// Callees: CTCBase::GetPlayerManager() 0x00686D40; CPlayerManager::GetMainPlayer() 0x00449970; CPlayer::
//          GetPControlledCreature() 0x00487DC0; IS_THING_ALIVE<CThing*>(CThing* const&) 0x0043DBD0 (__fastcall); std::bitset<>::
//          test(size_t) const 0x00410DE0 (interface 117); CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020
//          (inlined GetTC, key in the hero's frame slot); CBaseIntelligentPointer::GetPItem 0x00A01B50.
// Layout: the interface-117 component holds the building as a CIntelligentPointer<CThing> at +0x0c (as
//         CTCTrespasser::IsCurrentlyTrespassing 0x007BAE70).
// Shape: the hero (a CThingCreatureBase*) is kept in esi; IS_THING_ALIVE<CThing*> binds its const reference to a converted
//        temporary at [ebp-4] (so no reload after the call); that slot is then reused for the GetTC key;
//        nested ifs with one `xor al,al` exit.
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

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
struct CTCBuildingLocation {                    // the hero's interface-117 component (class name unknown)
    unsigned char _pad_0x00[0xc];
    CIntelligentPointer<CThing> PBuilding;          // +0x0c
};

class CThingCreatureBase : public CThing {};
class CThingPlayerCreature : public CThingCreatureBase { };
#include "rebuild_abi.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
#pragma optimize("s", on)
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;    // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCBase
{
public:
    virtual void v00();
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
};

// Naming (N3 S1_SIG3): Ego_r + FableWin ?BuildingContainsPlayer@CTCVillage@@AAE_NPAVCThingBuilding@@@Z (private, CThingBuilding*); CThingBuilding is
// forward-declared and compared as the CThing it starts with (offset 0).
class CThingBuilding;
class CTCVillage : public CTCBase { public:
private:
    bool BuildingContainsPlayer(CThingBuilding* building);
};

bool CTCVillage::BuildingContainsPlayer(CThingBuilding* building)
{
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero) && hero->HasTC(117)) {
        if (((CTCBuildingLocation*)hero->GetTC(117))->PBuilding.GetPItem() == (CThing*)building)
            return true;
    }
    return false;
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
