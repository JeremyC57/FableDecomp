// CTCVillage::OnCreate() -- takes the village def from the thing's def, copies its default stance to the hero, clears the guard respawn and curfew state, schedules the next guard respawn from the hero's renown ratio when the hero is alive, sets the light state from the time of day and resets the crier
// Leaf: ?OnCreate@CTCVillage@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00659164, 305 bytes (plain `ret`, `leave`).
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0; CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const ..>*) const 0x0042AF3C;
//          CDefClassBase::GetSubDef<CVillageDef>(CDefPointer<const CVillageDef>*) 0x0065F440 (into PDef);
//          CWorld::PeekMyPlayer() const 0x0049D9D0; CPlayer::GetPControlledCreature() 0x00487DC0;
//          CDefClassBase::GetSubDef<CVillagePeopleDef> 0x00512FE0; IS_THING_ALIVE<const CThing*>(const CThing* const&) 0x0043DBD0
//          (`__fastcall`); std::bitset<>::test(size_t) const 0x00410DE0 (interface 0x14); CVectorMap<ETCInterfaceType,
//          CTCBase*>::LowerBound 0x0040F020; the interface-0x14 component's ratio getter 0x005CDBBE (manifest
//          "ETCInterface_CalculateRatio"); __ftol2 0x00BFEA70; CTCBase::PeekWorld() const 0x00686A80; CGameTimeManager::
//          IsDay() const 0x006BB2C0; CTCVillage::ResetCrier() 0x00658E73; the defs' slot 1 on release.
// Layout (retail CTCVillage: one-pointer lists, so Ego_r.pdb - 0x8c from Initialised on; engine/CTCVillage.h carries PDB
//          offsets, hence a local model): InCurfew +0x84, PDef +0x94, StanceToHero +0x98, NextGuardRespawn +0xa4,
//          LightActiveStateToChange +0xcc, MaxFrameToAssignTask +0xd0; CThing def index (ushort) +0x8c, bitset +0x20,
//          interface map +0x44; CVillageDef::DefaultStanceToHero +0x38; CVillagePeopleDef GuardRespawnMaxRenownBasedOffset
//          +0xc0; CMainGameComponent::Get() +0x24 the world.
// Shape: frame-pointer size TU; the thing def and the people def are out-locals whose lookups are this TU's / link-time
//        knowledge (stand-ins below), so VC keeps the thing def in ebx (reloaded from its slot once ebx holds the 0x14
//        key) and the people def is read back for the release; the hero stays in edi: IS_THING_ALIVE<const CThing*> takes a converted
//        temporary copy (its frame word then holds the lookup key).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY     // homes 0x00485033 / 0x0048550C are size-mode copies
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // the real template body in the home's size mode: this pick-any copy equals 0x0042AF3C
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27      // CVillagePeopleDef: the PDB member list and the inline StatGetTypeName
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
class CThing;
class CTCBase;
class CThingBaseDef : public CDefClassBase { public: };
class CVillageDef : public CSubDefClassBase { public:
    unsigned char _pad_0x25[0x13];
    long          DefaultStanceToHero;          // +0x38 (EVillageStanceToHero)
};
class CGameDefinitionManager : public CDefinitionManager
{
};
// GetSubDef<CVillagePeopleDef> 0x00512FE0: the real template body (engine/CDefClassBase_GetSubDef.h, token for token) for this one
// type, called out of line in retail; VC7.1 sees that the caller's out pointer does not escape. GetSubDef<CVillageDef> 0x0065F440
// stays declared only (the primary template without a body), so it is a plain call. (An explicit specialization that is only declared
// makes cl 13.10.3077 fail with C1001 at the call.)
template <> inline
bool CDefClassBase::GetSubDef<CVillagePeopleDef>(CDefPointer<const CVillagePeopleDef>* def) const
{
    const CSubDefInfo* psub_def_info = GetPSubDefInfo(CVillagePeopleDef::StatGetTypeName());
    if (psub_def_info) {
        CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
        def->SetDynamicCast(pbase);
        return true;
    }
    return false;
}

#include "engine/CVectorMap.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char  _pad00[0x20];
    std::bitset<274>        m_present;                   // +0x20
    CInterfaceMap  m_interfaces;                // +0x44
    unsigned char  _pad54[0x38];
    unsigned short DefIndex;                    // +0x8c
    unsigned char  _pad8e[3];
    unsigned char  Flags91;                     // +0x91 bit 0: dead
    bool IsDead() const { return (Flags91 & 1) != 0; }
    bool HasTC(long type) const { return m_present.test(type); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (it == map->end() || interfaceType < it->first ? map->end() : it)->second;
    }
};
class CThingPlayerCreature : public CThing { };
#include "rebuild_abi.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

struct CTCRenownRatio {                         // the interface-0x14 component
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                // 0x00487DC0
};
class CWorld {
public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
private: public:
    unsigned char _pad_0x00[0x1c];
    class CGameTimeManager* PGameTimeManager;  // +0x1c
};
class CGameTimeManager { public:
    bool IsDay() const;                         // 0x006BB2C0
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x24];
    CWorld*       World;                        // +0x24
};

class CTCBase
{
public:
    virtual void v00();
    virtual void OnCreate();
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
    const CWorld& PeekWorld() const;   // 0x00686A80
};

class CTCVillage : public CTCBase {
public:
    virtual void OnCreate();
 public:
    CThing*       ParentThing;                  // +0x04 (CTCBase)
    unsigned char _pad_0x08[0x7c];
    bool          InCurfew;                     // +0x84
    unsigned char _pad_0x85[0xf];
    CDefPointer<const CVillageDef> PDef;        // +0x94
    long          StanceToHero;                 // +0x98
    long          TimeStopIndex;                // +0x9c
    long          AmountOfFineAlreadyPaid;      // +0xa0
    long          NextGuardRespawn;             // +0xa4
    unsigned char _pad_0xa8[0x24];
    bool          LightActiveStateToChange;     // +0xcc
    long          MaxFrameToAssignTask;         // +0xd0
    void ResetCrier();                          // 0x00658E73
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005CDBBE ?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ (was ?CalculateRatio@CTCRenownRatio@@QAEMXZ)
class CTCInventoryStats { public: float GetStatsPersonalityValueRenown(); };
void CTCVillage::OnCreate()
{
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(ParentThing->DefIndex, &thingDef);
    thingDef->GetSubDef(&PDef);
    StanceToHero = PDef->DefaultStanceToHero;
    NextGuardRespawn = 0;
    InCurfew = false;
    CThingPlayerCreature* hero = ((CPlayer*)((CWorld*)(CMainGameComponent::Get()->World))->PeekMyPlayer())->GetPControlledCreature();
    CDefPointer<const CVillagePeopleDef> peopleDef;
    if (thingDef->GetSubDef(&peopleDef) && IS_THING_ALIVE(hero) && hero->HasTC(0x14))
        NextGuardRespawn = (long)(reinterpret_cast<CTCInventoryStats*>(((CTCRenownRatio*)hero->GetTC(0x14)))->GetStatsPersonalityValueRenown()
                                  * peopleDef->GuardRespawnMaxRenownBasedOffset);
    LightActiveStateToChange = !PeekWorld().PGameTimeManager->IsDay();
    MaxFrameToAssignTask = -1;
    ResetCrier();
}

// Copies: VC7.1 writes the pick-any template copies at the END of the TU, in the optimize mode that holds there. Retail's
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound (0x0040F020) is the /O2 body, so the size mode of this row's own code ends here (back to the command line).
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
