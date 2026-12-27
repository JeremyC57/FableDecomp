// Leaf: ??0CCreatureAction_DragonSwoop@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@22@Z
// CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase&, const CCharString&, const C3DVector&, const C3DVector&, const C3DVector&) -- combat action (action code 150, silent sound pair) with the given animation and three swoop points
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4F40, length 143 bytes, `ret 14h` (five arguments). Vtable 0x012887D4.
// Callees: CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (manifest label
//          "CTCInGameMenu::SetPDef" is propagated).
// Shape: CSoundPair temporary zeroed from eax by its inline constructor; after the vtable store the animation name
//   argument is forwarded by reference, then the body copies each point into SwoopPoints[i]: a C3DVector POD
//   assignment addresses the element once with `lea` and copies three dwords through it.
// Layout: engine/CCreatureAction_DragonSwoop.h is the PDB build (SwoopPoints at +0x12c); the retail CCombatActionBase
//   is 0x114 bytes, so the array sits at +0x114 and the header is not used.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSWOOP_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSWOOP_CONSTRUCTORS
#define FABLE_RETAIL_DRAGON_SWOOP_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonSwoop.h"
CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase& owner, const CCharString& animation,
                                                         const C3DVector& point0, const C3DVector& point1, const C3DVector& point2)
    : CCombatActionBase(owner, 150, CSoundPair())
{
    SetCombatAnimation(animation);
    SwoopPoints[0] = point0;
    SwoopPoints[1] = point1;
    SwoopPoints[2] = point2;
}
