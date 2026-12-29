// CCreatureAction_CastWillSummonSpell::Initialise() -- base Initialise, add the owner's "CTCSummonSpell" component (AI cast level stored directly for an AI-state owner) and hand it the action's target when that is alive
// Leaf: ?Initialise@CCreatureAction_CastWillSummonSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B9B00, length 230 bytes (+ int3 padding), plain `ret` (virtual, no arguments).
// Callees: CCombatActionBase::Initialise 0x00857520 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("CTCSummonSpell" @ 0x0123C378),
// CThing::AddTC(const CCharString&, bool, CTCParamsBase*) 0x004C9D60, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 /
// dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C).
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLSUMMONSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCSUMMONSPELL
#define FABLE_RETAIL_CTCSUMMONSPELL_MINION
#define FABLE_RETAIL_VT_CTCSUMMONSPELL
#define FABLE_RETAIL_CTCSUMMONSPELL_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastWillSummonSpell.h"
#include "engine/CTCSummonSpell.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastWillSummonSpell::Initialise()
{
    CCombatActionBase::Initialise();
    CTCSummonSpell* ptc_summon_spell = GFDebugPDynamicCast(PCreature->AddTC("CTCSummonSpell", true, 0), (CTCSummonSpell*)0);
    if (PCreature->GetType() == 1)
        ptc_summon_spell->SetAICasting(LevelToCast);
    CIntelligentPointer<CThing> item_removed = PItemRemoved;
    if (IS_THING_ALIVE(item_removed))
        ptc_summon_spell->SetPItemRemoved(item_removed);
}
