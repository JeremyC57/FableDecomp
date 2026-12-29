// CTCBulletTime::SetPItemRemoved(CIntelligentPointer<CThing> item) -- store the thing taken out of the world during bullet time (PItemRemoved = item)
// Leaf: ?SetPItemRemoved@CTCBulletTime@@QAEXV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CEB50, 34 bytes (+ int3 padding), thiscall, `ret 8` (the 8-byte pointer by value).
// Name: FableWin.pdb. PItemRemoved stands at +0x3C only in CTCBulletTime (Ego_r.pdb), and the time-spell actions follow at 0x008CEB90.
// Form: an inline member, tc_bullet_time.hpp line 35 (line records of FableWin.pdb, object creature_action_special_abilities.obj). Retail expands it in
//   CCreatureAction_CastTimeSpell::Initialise 0x008CD730 (0x008CD7C7..0x008CD805); nothing in Fable.exe calls this copy.
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50, CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90, and
//   CBaseIntelligentPointer::~CBaseIntelligentPointer() 0x00A01C10 (the argument's destructor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_CTCBULLETTIME_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBULLETTIME_CAST_SETTERS
#include "engine/CThing.h"
#include "engine/CTCBulletTime.h"

// The body is the inline member in engine/CTCBulletTime.h (FABLE_RETAIL_CTCBULLETTIME_CAST_SETTERS).
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCBulletTime::* ReferenceSetPItemRemoved())(CIntelligentPointer<CThing>)
{
    return &CTCBulletTime::SetPItemRemoved;
}
}
