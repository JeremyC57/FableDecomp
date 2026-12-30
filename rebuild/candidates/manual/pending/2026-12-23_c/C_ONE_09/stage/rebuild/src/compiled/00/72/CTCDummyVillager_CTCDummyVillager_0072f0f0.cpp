// CTCDummyVillager::CTCDummyVillager(CThing&) -- CTCBase(thing), no def type, the home/work building and creature intelligent pointers (UIDs zero), never-recreate day/frame, respawnable, not a guard
// Leaf: ??0CTCDummyVillager@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCDummyVillager@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
//
// Retail 0x0072F0F0, 118 bytes (`ret 4`). Callees: CTCBase::CTCBase(CThing&) @ 0x00686800,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (three times; then the
// CIntelligentPointer<CThingBuilding> vtable 0x01244344 twice and CIntelligentPointer<CThingAICreature>
// 0x0123E7E0). The vtable store 0x01266CDC is CTCDummyVillager (rtti-vtables.tsv): the catalog label
// "CTCDPhysicalObstruction::CTCDPhysicalObstruction" is propagated.
// Layout = Ego_r.pdb CTCDummyVillager (0x50 bytes): DefType +0xc, HomeBuilding +0x10, HomeBuildingUID
// +0x18, WorkBuilding +0x20, WorkBuildingUID +0x28, Creature +0x30, CreatureUID +0x38,
// DayToBeRecreated +0x40, FrameToBeRecreated +0x44, Respawnable +0x48, Guard +0x49.
// Shape: plain initialisers in declaration order; one zero register (ebx), each pointer member
// addressed once in edi for its base ctor + vtable store.
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // the pointer's scalar deleting destructor is the function at 0x004D6931
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CThingBuilding;
class CThingAICreature;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;

class CTCDummyVillager : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
 public:                         // vtable 0x01266CDC
    unsigned long                         DefType;          // +0x0c
    CIntelligentPointer<CThingBuilding>   HomeBuilding;     // +0x10
    unsigned __int64                      HomeBuildingUID;  // +0x18
    CIntelligentPointer<CThingBuilding>   WorkBuilding;     // +0x20
    unsigned __int64                      WorkBuildingUID;  // +0x28
    CIntelligentPointer<CThingAICreature> Creature;         // +0x30
    unsigned __int64                      CreatureUID;      // +0x38
    long                                  DayToBeRecreated; // +0x40
    long                                  FrameToBeRecreated; // +0x44
    bool                                  Respawnable;      // +0x48
    bool                                  Guard;            // +0x49
    CTCDummyVillager(CThing& thing);
};

CTCDummyVillager::CTCDummyVillager(CThing& thing)
    : CTCBase(thing)
    , DefType(0)
    , HomeBuilding()
    , HomeBuildingUID(0)
    , WorkBuilding()
    , WorkBuildingUID(0)
    , Creature()
    , CreatureUID(0)
    , DayToBeRecreated(0x7fffffff)
    , FrameToBeRecreated(0x7fffffff)
    , Respawnable(true)
    , Guard(false)
{
}