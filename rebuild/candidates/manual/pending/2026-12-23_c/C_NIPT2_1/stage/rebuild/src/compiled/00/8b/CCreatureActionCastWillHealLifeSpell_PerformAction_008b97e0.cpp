// Leaf: ?PerformAction@CCreatureAction_CastWillHealLifeSpell@@UAEXXZ
// CCreatureAction_CastWillHealLifeSpell::PerformAction() -- add the owner's "CTCHealLife" component (AI cast level for an AI-state owner), hand it the action's target when that is alive, and start its healing effect
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B97E0, length 237 bytes (+ int3 padding), plain `ret` (virtual, no arguments).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("CTCHealLife" @ 0x0123D19C),
// CThing::AddTC(const CCharString&, bool, CTCParamsBase*) 0x004C9D60, CTCHealLife::SetAICast(long) 0x007C3EA0, CTCHealLife::StartHealingEffect 0x007C4430, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 /
// dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// The item is handed over with SetPItemRemoved(CIntelligentPointer<CThing>), by value (FableWin.pdb; expanded in retail): that is the copy of the pointer in the bytes. The argument is made by the
// converting constructor for a source that is not const, as in FableWin.exe (0x02A1AA70 ??$?0VCThing@@@?$CIntelligentPointer@VCThing@@@@QAE@AAV0@@Z): with the copy constructor VC7.1 swaps edi and esi.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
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
#define FABLE_RETAIL_CTCHEALLIFE_SETAICAST
#define FABLE_RETAIL_CTCHEALLIFE_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCHealLife.h"
#include "engine/ThingAlive.h"

class CCreatureAction_CastWillHealLifeSpell : public CCombatActionBase { public:   // no shared header
    long Level;                            // +0x114 (PDB +0x12c)
    virtual void PerformAction();
};

void CCreatureAction_CastWillHealLifeSpell::PerformAction()
{
    CTCHealLife* ptc_heal_life = GFDebugPDynamicCast(PCreature->AddTC("CTCHealLife", true, 0), (CTCHealLife*)0);
    if (PCreature->GetType() == 1)
        ptc_heal_life->SetAICast(Level);
    CIntelligentPointer<CThing> item_removed = PItemRemoved;
    if (IS_THING_ALIVE(item_removed))
        ptc_heal_life->SetPItemRemoved(item_removed);
    ptc_heal_life->StartHealingEffect();
}
