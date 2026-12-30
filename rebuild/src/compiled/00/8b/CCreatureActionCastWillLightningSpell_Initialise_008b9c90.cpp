// CCreatureAction_CastWillLightningSpell::Initialise() -- gives the creature a new CTCWillLightning, sets the computer cast up and passes the removed item on
// Leaf: ?Initialise@CCreatureAction_CastWillLightningSpell@@UAEXXZ
// Retail: Fable.exe @ 0x008B9C90, 316 bytes. Base Initialise 0x00857520, RemoveTC 0x004C9840 (type 0x94, TCI_WILL_LIGHTNING), AddTC 0x004C9D60.
// Classes: the shared headers. CCombatActionBase: PCreature +0x08, PItemRemoved +0x2c, PTarget +0xa8; Level +0x114, Secs +0x118;
// CTCWillLightning::PItemRemoved +0x11 (retail `lea [component+0x11]`). SetPItemRemoved (its body also stands at 0x008BD610) is in place here.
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
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_SETTARGETOVERRIDE
#define FABLE_RETAIL_CTCWILLLIGHTNING_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillLightningSpell.h"
#include "engine/CTCWillLightning.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastWillLightningSpell::Initialise()
{
    CCombatActionBase::Initialise();
    PCreature->RemoveTC(TCI_WILL_LIGHTNING);
    CTCWillLightning* ptc_will_lightning = GFDebugPDynamicCast(PCreature->AddTC("CTCWillLightning", true, 0), (CTCWillLightning*)0);
    if (PCreature->GetType() == 1) {
        ptc_will_lightning->SetAICasting(Level);
        ptc_will_lightning->SetTimeToCastLightning(Secs);
        if (IS_THING_ALIVE(PTarget))
            ptc_will_lightning->SetTargetOverride(*PTarget);
    }
    CIntelligentPointer<CThing> item_removed = PItemRemoved;
    if (IS_THING_ALIVE(item_removed))
        ptc_will_lightning->SetPItemRemoved(item_removed);
}
