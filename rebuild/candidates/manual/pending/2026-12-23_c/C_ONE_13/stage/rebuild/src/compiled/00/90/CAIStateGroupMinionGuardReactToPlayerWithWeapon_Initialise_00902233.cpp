// Leaf: ?Initialise@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&) -- clear the warning record and the player pointer, then the base initialisation.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00902233, length 97 bytes, `ret 14h`, frame pointer kept
// Name fix (PLAN3 S2_LV1; T3 nf476): the priority is the MS forward enum EScriptAIPriority (Ego_r + FableWin), so the self is
//   ?Initialise@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (was `...JJABVCCharString@@@Z`, a `long` priority) and the base call binds the 0x008FCEC0 self
//   ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (was the non-virtual stand-in ?Initialise@CAIStateGroupBase@@QAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z). Bytes unchanged.
// (`push ebp ; mov ebp,esp` with `leave`) and the size-optimised `and dword ptr [esi+14h],0` zero stores:
// this translation unit was built for size, reproduced in-source with `#pragma optimize("s", on)` (VC7.1 keeps the frame pointer by itself).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice),
// GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 on the converting temporary (vtable 0x01231C4C
// = CIntelligentPointer<CThingPlayerCreature>), then CAIStateGroupBase::Initialise @ 0x008FCEC0 with the five
// arguments pushed straight from the frame (`push dword ptr [ebp+..]`).
// Shape: three plain longs zeroed first (+0x14 warning source, +0x18, +0x1c last warning id -- the members
// the landed CheckForOtherGuardsNewWarning @ 0x00939D70 writes), then `PPlayer = 0` at +0x20 through the
// converting temporary + inline `SetPItem(other.GetPItem())` assignment. No engine header for this class.
// Inline-budget: FABLE_FORCEINLINE on the pointer's (T*) constructor and operator= (the two *_FORCEINLINE switches of
//   engine/CIntelligentPointer.h) -- `PPlayer = 0`: retail expands both (0x00A01B10, vtable 0x01231C4C, SetPItem, GetPItem, SetPItem); under
//   optimize("s") VC7.1 calls them: without the constructor's switch the row is 80 bytes, without the assignment's 92, retail 97.
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
class CAIBrain;
class CThingAICreature;
class CCharString;
enum EScriptAIPriority;                    // MS forward enum (int-sized)

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    unsigned char _pad[0x10];               // +0x04..+0x13
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name);  // 0x008FCEC0
};

struct CAIStateGroup_MinionGuardReactToPlayerWithWeapon : CAIStateGroupBase {
    void* m_pWarningSource;                 // +0x14
    long m_frameWarned;                     // +0x18
    long m_lastWarningId;                   // +0x1c
    CIntelligentPointer<CThingPlayerCreature> PPlayer;   // +0x20
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name);
};

void CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name)
{
    m_pWarningSource = 0;
    m_frameWarned = 0;
    m_lastWarningId = 0;
    PPlayer = 0;
    CAIStateGroupBase::Initialise(brain, creature, id, priority, name);
}
#ifdef _MSC_VER
#pragma optimize("", on)     // ??_G of CIntelligentPointer<CThingPlayerCreature> 0x0044AA60 is a speed copy; VC7.1 takes the mode at the end of the file
#endif
