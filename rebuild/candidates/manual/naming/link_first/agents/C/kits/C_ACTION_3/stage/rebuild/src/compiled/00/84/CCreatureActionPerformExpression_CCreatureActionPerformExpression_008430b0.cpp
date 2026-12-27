// Leaf: ??0CCreatureAction_PerformExpression@@QAE@AAVCThingCreatureBase@@PAVCThing@@ABV?$CDefPointer@$$CBVCExpressionDef@@@@JJJJ@Z
// CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(CThingCreatureBase&, CThing*, const CDefPointer<const CExpressionDef>&, long, long, long, long)
//   -- start an expression: base action on the def's Animation, then (non-zero duration) the extendable "Into"/"ToOther" variants
// Retail: Fable.exe (TLC, VC7.1) @ 0x008430B0, 608 bytes, `ret 1Ch`. Vtable 0x012743DC (CCreatureAction_PerformExpression,
//   same store as the landed copy ctor 0x0084BD40); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Callees: CDefStringTable::GetString(CDefString) 0x009D49B0 on the global table 0x013CA828, GetRandomLoadedAnim
//   (__fastcall) 0x006924B0, CCreatureActionBase ctor 0x00693B30, CCharString dtor 0x0099EAE0, CBaseIntelligentPointer
//   ctor/GetPItem/SetPItem 0x00A01B10/0x00A01B50/0x00A01B90, CDefString::operator!=(const char*) 0x005FA740,
//   CCreatureActionBase::SetAnimation 0x00693030.
// Layout: engine/CCreatureAction_PerformExpression.h is a flat PDB-offset view (base 0xb4); the retail CCreatureActionBase
//   is 0xa8 bytes (landed 0x0084BD40), so members sit at PDB - 0x0c. CExpressionDef: retail offsets are PDB - 4
//   (Animation +0x3c, AnimationInto +0x40, AnimationToOther +0x4c, AnimationToOtherInto +0x50, Extendable +0x84).
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CCreatureAction_PerformExpression.h declares (NF533-1); the
//   owner is a reference (was a pointer, forwarded only; R489-3). Was
//   ??0CCreatureAction_PerformExpression@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABV?$CDefPointer@$$CBVCExpressionDef@@@@JJJJ@Z.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#include "engine/CThingCreatureBase.h"
#include "engine/CExpressionDef.h"
#include "engine/CCreatureAction_PerformExpression.h"
CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(CThingCreatureBase& owner, CThing* performTo, const CDefPointer<const CExpressionDef>& def, long itemDefIndex, long duration, long extraData1, long extraData2)
    : CCreatureActionBase(owner, (float)duration, 0.0f, GetRandomAnimFromName(owner, def->Animation), CSoundPair(), 0, 0)
    , PExpressionDef(def)
    , PPerformToThing(performTo)
    , ExpressionItemDefIndex(itemDefIndex)
    , EmoteIconAdded(false)
    , ReplacedAction(false)
    , Extended(false)
    , ButtonHeld(false)
    , SoundEffectID(0)
    , ExtraData1(extraData1)
    , ExtraData2(extraData2)
{
    if (duration == 0.0f) {
        TotalTime = 0;
        return;
    }
    if (PExpressionDef->Extendable) {
        if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOtherInto != "") {
            SetAnimation(GetRandomAnimFromName(*PCreature, PExpressionDef->AnimationToOtherInto), -1.0f, 0.0f);
            Extended = true;
        } else if (PExpressionDef->AnimationInto != "") {
            SetAnimation(GetRandomAnimFromName(*PCreature, PExpressionDef->AnimationInto), -1.0f, 0.0f);
            Extended = true;
        } else {
            SetAnimation(GetRandomAnimFromName(*PCreature, PExpressionDef->Animation), -1.0f, 0.0f);
        }
    } else if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOther != "") {
        SetAnimation(GetRandomAnimFromName(*PCreature, PExpressionDef->AnimationToOther), -1.0f, 0.0f);
    }
}
