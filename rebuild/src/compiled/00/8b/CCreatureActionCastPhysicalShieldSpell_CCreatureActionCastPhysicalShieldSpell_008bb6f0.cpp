// CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase&, long, bool, const CCharString&, long, float) -- the
//   out-of-line constructor: CCombatActionBase(creature, 150, CSoundPair()), the cast settings, then the combat animation: the given name (OneAnimCast), or
//   "ST_RELEASE_PHYSICAL_SHIELD" when the name is empty
// Leaf: ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@JM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BB6F0, 212 bytes, thiscall, `ret 18h`; vtable 0x0127BDCC.
// Name: Ego_r.pdb 0x008F3C30 + FableWin.pdb 0x02A188D0 ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@JM@Z (public).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030, ??8?$CBasicString@D@@QBE_NPBD@Z 0x004115A0 (the inline
//   CCharString::operator==(const char*): a null string compares "" with the strcmp intrinsic, `repz cmpsb`), ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z
//   0x008574D0, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0.
// Port + respell (agent BEH49, 2026-12-07, run uPS): was the pointer form ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@PAVCThingCreatureBase@@J_NABVCCharString@@JM@Z
//   over a row-local class with a hand-split `== ""` test (goto) over row-local CCharString internals; now the PDB reference form on the shared action
//   header (FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD + its NF74 _CTOR, RTTI_DECLS and the new _OVERRIDES: the full vftable 0x0127BDCC) and the shared
//   fable_string.h operator==. The callers already bind this spelling (0x008E0060; NF74).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELDSPELL_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_OVERRIDES
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_CastPhysicalShieldSpell.h"

CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase& creature, long levelToCast, bool immediateCast,
                                                                                 const CCharString& animationName, long timeLimit, float shieldHealth)
    : CCombatActionBase(creature, 150, CSoundPair())
    , ImmediateCast(immediateCast)
    , LevelToCast(levelToCast)
    , TimeLimit(timeLimit)
    , ShieldHealth(shieldHealth)
{
    if (animationName == "") {
        OneAnimCast = false;
        CCharString name("ST_RELEASE_PHYSICAL_SHIELD");   // a named local (a bare temporary reuses eax: GOTCHAS)
        SetCombatAnimation(name);
    } else {
        OneAnimCast = true;
        SetCombatAnimation(animationName);
    }
}
