// CAIStateGroup_CreatureSeekEnemyUnderground::OnActivate() -- forgets the enemy, remembers where the creature went underground, then runs the idle-underground activation
// Leaf: ?OnActivate@CAIStateGroup_CreatureSeekEnemyUnderground@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00920990, length 103 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (twice),
// ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10, CThing::GetPosition @ 0x004C73D0,
// CAIStateGroup_CreatureIdleUnderground::OnActivate @ 0x009208E0 (the base implementation, called non-virtually).
// Shape: `PEnemy = CIntelligentPointer<const CThing>(0)` -- a frame temporary built by the inline converting
// constructor (base ctor, vtable 0x01237F1C, SetPItem(0)), assigned through the inline operator=
// (SetPItem(other.GetPItem())), destroyed through the base destructor; RisePos is a plain POD C3DVector assigned
// with the IMPLICIT assignment (`lea ecx,[esi+1Ch]` then three dword moves through ecx, edx reused for X and Y);
// a user memberwise operator= (inline or __forceinline) or a pointer local folds the stores into [esi+1Ch..24h].
// Model: local (no engine header for this class; it derives from CAIStateGroup_CreatureIdleUnderground).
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IDLE_BASE
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IMPLICIT_CTOR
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
#include "engine/CAIStateGroup_CreatureSeekEnemyUnderground.h"
#include "engine/CAIStateGroup_CreatureIdleUnderground.h"

void CAIStateGroup_CreatureSeekEnemyUnderground::OnActivate()
{
    PEnemy = CIntelligentPointer<const CThing>(0);
    RisePos = GetCreature().GetPos();
    CAIStateGroup_CreatureIdleUnderground::OnActivate();
}
