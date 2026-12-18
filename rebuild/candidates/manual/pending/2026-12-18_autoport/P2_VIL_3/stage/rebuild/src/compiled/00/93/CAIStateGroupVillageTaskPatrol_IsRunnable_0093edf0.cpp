// Leaf: ?IsRunnable@CAIStateGroup_VillageTaskPatrol@@UAE_NXZ
// CAIStateGroup_VillageTaskPatrol::IsRunnable() -- runnable when the task's village lists this creature as a patroller
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093EDF0, length 65 bytes (+ int3 padding).
// Callees: GFGetPVillageInterface @ 0x007EE540 (__fastcall on the villager component pointer at
// +0x14: the component's village thing (+0x10) interface 0x22, or null; the manifest's
// IS_THING_ALIVE label is propagated),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the pointer at +0x18), virtual slot 10 (+0x28)
// on this when that item exists, CTCVillage::GetBestPatrolTaskForThing(const CThing&) @ 0x00658E90 (forwards to
// PatrolTasks +0x54; was the stand-in HasPatroller) with PBrain->Creature.
// Shape: nested if with the shared `xor al,al` false tail at the end (an early `return false`
// duplicates the epilogue inline); the village interface is kept in edi; the slot-10 call is a
// side effect guarded by the pointer at +0x18; the final `!= 0` of the long result is the
// `neg ; sbb ; neg` idiom (int expression converted to the bool return).
class CThing;

class CVillageTaskPatrol;
class CTCVillage { public:
    CVillageTaskPatrol* GetBestPatrolTaskForThing(const CThing& thing);   // 0x00658E90 (Ego_r.pdb / FableWin.pdb)
};

struct CTCVillager;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* Creature;                           // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void OnTaskThingFound();            // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

struct CAIStateGroup_VillageTaskPatrol : CAIStateGroupBase {
    CTCVillager* PVillager;                     // +0x14 the creature's villager component
    CIntelligentPointer<CThing> PTaskThing;         // +0x18 CIntelligentPointer<CThing>
    virtual bool IsRunnable();
};

bool CAIStateGroup_VillageTaskPatrol::IsRunnable()
{
    CTCVillage* village = ((CTCVillageMember*)PVillager)->GetPVillage();
    if (village != 0) {
        if (PTaskThing.GetPItem() != 0)
            OnTaskThingFound();
        CThing* creature = PBrain->Creature;
        return village->GetBestPatrolTaskForThing(*creature) != 0;
    }
    return false;
}