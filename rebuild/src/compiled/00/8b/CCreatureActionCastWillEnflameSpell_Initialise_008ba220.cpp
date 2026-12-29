// CCreatureAction_CastWillEnflameSpell::Initialise() -- base Initialise, then the owner's CTCWillEnflame component (looked up, or added by name when missing) is activated and aimed at the action's target with the Z-targetting flag; an AI-state owner gives it the cast level, and a live target thing is handed over too
// Leaf: ?Initialise@CCreatureAction_CastWillEnflameSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BA220, 323 bytes (336 with padding).
// Callees: CCombatActionBase::Initialise 0x00857520 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50, ctor 0x00A01B10,
//          SetPItem 0x00A01B90, dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C); CVectorMap::LowerBound
//          0x0040F020 (inlined GetInterface, type 0x95 = bit 21 of the bitset dword +0x30); CThing::AddTC(const
//          CCharString&, bool, CTCParamsBase*) 0x004C9D60 with the "CTCWillEnflame" literal 0x0123C444 (CCharString
//          ctor 0x0099EBF0 / dtor 0x0099EAE0); CTCWillEnflame::SetPTarget(CThing*, bool) 0x007A4350 (label from the
//          propagated CTCAssassinRush name).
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLENFLAMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCWILLENFLAME_SETPTARGET
#define FABLE_RETAIL_CTCWILLENFLAME_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastWillEnflameSpell.h"
#include "engine/CTCWillEnflame.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastWillEnflameSpell::Initialise()
{
    CCombatActionBase::Initialise();
    CTCWillEnflame* ptc_will_enflame;
    if (!PCreature->GetTC(&ptc_will_enflame))
        ptc_will_enflame = GFDebugPDynamicCast(PCreature->AddTC("CTCWillEnflame", true, 0), (CTCWillEnflame*)0);
    ptc_will_enflame->SetEnflameActionInitialised(true);
    CThing* target = PTarget.Get();
    ptc_will_enflame->SetPTarget(target, IsZTargetting);
    if (PCreature->GetType() == 1)
        ptc_will_enflame->SetAICasting(Level);
    CIntelligentPointer<CThing> item_removed = PItemRemoved;
    if (IS_THING_ALIVE(item_removed))
        ptc_will_enflame->SetPItemRemoved(item_removed);
}
