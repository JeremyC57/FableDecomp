// CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(CThingCreatureBase&, const C3DVector&, float, bool, long, CCountedPointer<CCreatureActionBase>) -- override form: base CCombatActionBase(owner, 150, zeroed sound), Override set, Dir, Distance, UseCollision, Level, FinalAction, IsZTargetting clear; animation "ST_CAST_ASSASSIN_RUSH"
// Leaf: ??0CCreatureAction_CastAssassinRush@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@M_NJV?$CCountedPointer@VCCreatureActionBase@@@@@Z
// Name (agentNF32, 2026-11-12): Ego_r.pdb 0x00905670 + FableWin.pdb 0x029F92D0 (same mangled symbol): owner by reference and a
//   CCountedPointer<CCreatureActionBase> by value (engine/CCountedPointer.h); row 0x009735D0 RushToPos binds this symbol.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE1B0, length 221 bytes (+ int3 padding), `ret 1Ch`. Vtable 0x01284254.
// Callees: the CCombatActionBase constructor (0x00858030 owner form / 0x00857F30 owner+target form), CCharString ctor 0x0099EBF0 /
// dtor 0x0099EAE0 ("ST_CAST_ASSASSIN_RUSH" @ 0x01284238), SetAnimationName 0x008574D0, operator delete 0x00BFE9BC (the by-value
// FinalAction's count block when its last reference goes).
// Shape: init-list members in declaration order (Override, Dir, Distance, Level, FinalAction copy -- `inc [Info]` when non-null --,
// UseCollision, IsZTargetting); the scoped named animation string; the by-value CCountedPointer<CCreatureActionBase> parameter is
// destroyed by the callee at the end (dec, destroy through the block's pointer-to-member, delete the block).
// Layout: byte-packed like the landed copy constructor 0x008CEF50 (PDB header + 0x18 = retail offsets in the comments).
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
#define FABLE_RETAIL_CCREATUREACTION_CASTASSASSINRUSH
#define FABLE_RETAIL_CCREATUREACTION_CASTASSASSINRUSH_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_CASTASSASSINRUSH_UNTARGETEDCTOR
#define FABLE_RETAIL_VT_CCREATUREACTION_CASTASSASSINRUSH
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastAssassinRush.h"
CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(CThingCreatureBase& owner, const C3DVector& dir, float distance, bool useCollision, long level, CCountedPointer<CCreatureActionBase> finalAction)
    : CCombatActionBase(owner, 150, CSoundPair())
    , Override(true)
    , Dir(dir)
    , Distance(distance)
    , Level(level)
    , FinalAction(finalAction)
    , UseCollision(useCollision)
    , IsZTargetting(false)
{
    {
        CCharString name("ST_CAST_ASSASSIN_RUSH");
        SetCombatAnimation(name);
    }
}
