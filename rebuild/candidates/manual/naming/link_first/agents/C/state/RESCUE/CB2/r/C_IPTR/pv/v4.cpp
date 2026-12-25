// CAIStateGroup_VillageTaskHorn::IsRunnable() -- clear the task thing, then take the village's horn for this
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// creature (when the villager has a village); runnable when a horn was found.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00940820, length 164 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor
// @ 0x00A01C10 (two converting temporaries, CIntelligentPointer<CThing> vtable 0x0128B0A8), GFGetPVillageInterface
// @ 0x007EE540 (__fastcall on the villager pointer +0x14; the manifest's IS_THING_ALIVE label is propagated),
// CTCVillage::GetHornForCreature(CThing*) @ 0x006590D4 (manifest "_Umove<EWeaponClass*>" is propagated).
// Shape: `PTaskThing = 0;` and `PTaskThing = horn;` are the converting temporary (inline ctor + vtable store +
// SetPItem) and the inline operator= (`SetPItem(other.GetPItem())`); the pointer's address is formed once (edi);
// the pointer-to-bool return is `neg ; sbb ; neg`. Same model as the landed sibling 0x0093EDF0.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CVILLAGETASKHORN
class CThing;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVillageTaskHorn.h"

class CVillageTaskHorn;

class CTCVillage { public:
    CThing* GetHornForCreature(CThing* creature);   // 0x006590D4
};

struct CTCVillager;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    CThing* GetCreature() const { return PBrain->PCreature; }
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

struct CAIStateGroup_VillageTaskHorn : CAIStateGroupBase {
    CTCVillager* PVillager;                     // +0x14 the creature's villager component
    CIntelligentPointer<CVillageTaskHorn> PTaskThing;        // +0x18 CIntelligentPointer<CThing>
    virtual bool IsRunnable();
};

template<> inline CIntelligentPointer<CVillageTaskHorn>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer();
#pragma optimize("s", on)
template<> inline CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<CVillageTaskHorn>) == 8);
#pragma optimize("", on)
bool CAIStateGroup_VillageTaskHorn::IsRunnable()
{
    PTaskThing = 0;
    CTCVillage* village = ((CTCVillageMember*)PVillager)->GetPVillage();
    if (village != 0) {
        PTaskThing = (CVillageTaskHorn*)village->GetHornForCreature(GetCreature());
    }
    return ((CThing*)PTaskThing.GetPItem()) != 0;
}
