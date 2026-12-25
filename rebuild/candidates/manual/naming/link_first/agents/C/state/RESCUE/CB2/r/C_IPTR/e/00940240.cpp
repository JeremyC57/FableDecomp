// CAIStateGroup_VillageTaskPickCrops::Cleanup() -- hand the remembered crop field back to the creature's village
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Grade: RELOCATION_MATCH -- landing retry: named creature local before RemoveThingFromTask (fixes the eax push)
// (RemoveThingFromTask) and clear PTaskThing.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00940240, length 208 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined HasTC +
// entry-returning FindEntry, villager 0x23 = bit 3 of +0x24), GFGetPVillageInterface @ 0x007EE540 (__fastcall),
// CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase>, CThing*) @ 0x00659EFC (the by-value pointer
// built in its argument slot: ctor @ 0x00A01B10, vtable 0x0125A8A4, SetPItem @ 0x00A01B90 from PTaskThing), then
// `PTaskThing = 0` through the converting temporary (vtable 0x0128B0A0) and its dtor @ 0x00A01C10.
// Shape: the bool HasTC result is spilled to a frame byte (`shr ecx,3 ; and cl,1 ; mov [esp+13h],cl`); the
// by-value argument's converting ctor takes the source pointer by reference (GetPItem after the vtable store).
// No engine-header member names beyond the padding; local model.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CVILLAGETASKBASE
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
class CTCBase;
struct CTCVillager;
class CTCVillage;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;


class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CVillageTaskBase.h"
#include "engine/CVillageTaskPickCrops.h"

class CThing;
class CVillageTaskBase;
class CVillageTaskPickCrops;

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};


class CTCVillage { public:
    void RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, CThing* creature);   // 0x00659EFC
};

struct CAIStateGroup_VillageTaskPickCrops : CAIStateGroupBase {
    CIntelligentPointer<CVillageTaskPickCrops> PTaskThing;        // +0x14 CIntelligentPointer<CThing>
    virtual void Cleanup();
};

void CAIStateGroup_VillageTaskPickCrops::Cleanup()
{
    if (((CThing*)PTaskThing.GetPItem()) != 0) {
        bool hasVillager = PBrain->PCreature->HasTC(0x23);
        if (hasVillager) {
            CTCVillage* village = ((CTCVillageMember*)((CTCVillager*)PBrain->PCreature->FindEntry(0x23)->second))->GetPVillage();
            CThing* creature = PBrain->PCreature;
            village->RemoveThingFromTask(PTaskThing, creature);
        }
        if (hasVillager)
            PTaskThing = 0;
    }
}