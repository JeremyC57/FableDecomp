// CAIStateGroup_FireflyWander::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// Leaf: ?Initialise@CAIStateGroup_FireflyWander@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?Initialise@CAIStateGroup_FireflyWander@@QAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z; the PDB spelling (Ego_r + FableWin) at retail vftable 0x01289578 slot 1 = 0x00911F20.
//   `typedef long EScriptAIPriority` -> `enum EScriptAIPriority { }` (W4 in both PDB spellings) and both Initialise declarations virtual; the base call now
//   references 0x008FCEC0's own self spelling ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00911F20, length 95 bytes.
// Callees: CThing::GetPosition @ 0x006A4D00 (manifest "CVertexBufferWin32::DoSizeof" is a propagated label; the
// callee returns a C3DVector* the caller copies three floats from), CAIStateGroupBase::Initialise @ 0x008FCEC0.
//
// Shape: the creature's position is copied into the wander centre at +0x24 (three dword moves through
// `lea ecx,[esi+24h]`, the compiler's own C3DVector copy), the frame counter at +0x30 is zeroed and three
// wander parameters are set (0.7f at +0x14, 2.5f at +0x1c, 6.0f at +0x20; +0x18 is left alone), then the
// base Initialise runs with the five arguments re-pushed (`ret 14h`). The scheduler sinks the four constant
// stores below the argument pushes. The CAIStateGroup_FlyingThingBase layout (+0x14..+0x20, see its
// constructor @ 0x009126C0) is modelled locally; no engine header exists for either class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_FireflyWander.h"

void CAIStateGroup_FireflyWander::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority, const CCharString& name)
{
    StartPos = creature.PeekPos();
    FrameLastChanged = 0;
    MinHeightToKeepAboveGround = 0.7f;
    MaxHeightAboveGround = 2.5f;
    FlightRange = 6.0f;
    CAIStateGroupBase::Initialise(brain, creature, priority, script_priority, name);
}
