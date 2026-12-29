// CCreatureAction_CastTimeSpell::Initialise() -- base Initialise; if the owner has no bullet-time component yet, add "CTCBulletTime" and hand it the action's target when that is alive
// Leaf: ?Initialise@CCreatureAction_CastTimeSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CD730, length 229 bytes (+ int3 padding), plain `ret` (virtual, no arguments).
// Callees: CCombatActionBase::Initialise 0x00857520 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString ctor 0x0099EBF0 /
// dtor 0x0099EAE0 ("CTCBulletTime" @ 0x0123C408), CThing::AddTC(const CCharString&, bool, CTCParamsBase*) 0x004C9D60,
// CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C).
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
#define FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_CTCBULLETTIME_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBULLETTIME_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastTimeSpell.h"
#include "engine/CTCBulletTime.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastTimeSpell::Initialise()
{
    CCombatActionBase::Initialise();
    if (!PCreature->HasTC(TCI_BULLET_TIME)) {
        CTCBulletTime* ptc_bullet_time = GFDebugPDynamicCast(PCreature->AddTC("CTCBulletTime", true, 0), (CTCBulletTime*)0);
        CIntelligentPointer<CThing> item_removed = PItemRemoved;
        if (IS_THING_ALIVE(item_removed))
            ptc_bullet_time->SetPItemRemoved(item_removed);
    }
}
