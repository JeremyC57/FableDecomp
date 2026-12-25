// CAIStateGroup_MinionHawkingFromStall::OnReplace() -- drop the stall pointer and stop the creature's speech.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094BAD0, length 77 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice),
// GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 on the converting temporary (vtable 0x0123E7D8 =
// CIntelligentPointer<CThingCreatureBase>), then the creature's StopSpeaking @ 0x00864580 (manifest: __fastcall
// taking the creature in ecx -- modelled as a no-argument member, which emits the same `mov ecx ; call`).
// `PStall = 0` on the member at +0x18 is the converting-temporary + inline `SetPItem(other.GetPItem())` shape;
// the temporary is destroyed before the creature call. No engine header; layout local (+0x14 is a long
// before the pointer), names descriptive.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFPOINTER
class CThing;

class CThingCreatureBase;
namespace NCreatureAI {
void __fastcall StopSpeaking(CThingCreatureBase& creature);   // 0x00864580 (NF35: Ego_r + FableWin ?StopSpeaking@NCreatureAI@@YIXAAVCThingCreatureBase@@@Z; was a member)
}

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"


class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* Creature;           // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                       // +0x04
    unsigned char _pad[0xc];                // +0x08..+0x13
};

struct CAIStateGroup_MinionHawkingFromStall : CAIStateGroupBase {
    long m_hawkState;                       // +0x14
    CIntelligentPointer<CThingCreatureBase> PStall;             // +0x18 CIntelligentPointer<CThingCreatureBase>
    virtual void OnReplace();
};

void CAIStateGroup_MinionHawkingFromStall::OnReplace()
{
    PStall = 0;
    NCreatureAI::StopSpeaking(*PBrain->Creature);
}