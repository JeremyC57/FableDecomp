// CCreatureAction_CastWillDrainLifeSpell::PerformAction() -- when the target is alive and the caster has its spell-casting component (interface 8), add a CTCDrainLife component, point the caster's spell at the target, give an AI-state caster the action's cast parameters, and hand a live target thing to the drain
// Leaf: ?PerformAction@CCreatureAction_CastWillDrainLifeSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BA7F0, 375 bytes (384 with padding).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, ctor 0x00A01B10, SetPItem 0x00A01B90, dtor 0x00A01C10
//          (CIntelligentPointer<CThing> vtable 0x01238C6C); CVectorMap::LowerBound 0x0040F020 (inlined GetInterface,
//          type 8 = bit 8 of the bitset dword +0x20); CThing::AddTC(const CCharString&, bool, CTCParamsBase*)
//          0x004C9D60 with "CTCDrainLife" 0x0123D18C (CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0); the spell
//          component's virtual slot 34 (+0x88); CTCDrainLife::SetAICast(long, long) 0x007C3040.
// The item is handed over with SetPItemRemoved(CIntelligentPointer<CThing>), by value (FableWin.pdb; expanded in retail): that is the copy of the pointer in the bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCDRAINLIFE_PASS22
#define FABLE_RETAIL_CTCDRAINLIFE_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
class CSpecialAbilitiesDrainLifeDef;
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
#include "engine/CTCDrainLife.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastWillDrainLifeSpell::PerformAction()
{
    if (IS_THING_ALIVE(PTarget)) {
        CTCTargetingBase* ptc_targeting;
        if (PCreature->GetTC(&ptc_targeting)) {
            CTCDrainLife* ptc_drain_life = GFDebugPDynamicCast(PCreature->AddTC("CTCDrainLife", true, 0), (CTCDrainLife*)0);
            ptc_targeting->SetPTargetedThing(PTarget.Get());
            if (PCreature->GetType() == 1)
                ptc_drain_life->SetAICast(Level, DrainDefIndex);
            CIntelligentPointer<CThing> item_removed = PItemRemoved;
            if (IS_THING_ALIVE(item_removed))
                ptc_drain_life->SetPItemRemoved(item_removed);
        }
    }
}
