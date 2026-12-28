// CGameScriptInterface::EntitySetAlwaysBlockAttacksFromThing(const CScriptThing&, const CScriptThing&, bool) const -- the entity always blocks the attacks of a thing, or no longer
// Leaf: ?EntitySetAlwaysBlockAttacksFromThing@CGameScriptInterface@@UBEXABVCScriptThing@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089DFF0, slot 459 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ADDTHINGTOALWAYSBLOCK_DECL
#define FABLE_RETAIL_CTCCOMBAT_REMOVETHINGTOALWAYSBLOCK_DECL
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CGameScriptInterface::EntitySetAlwaysBlockAttacksFromThing(const CScriptThing& entity, const CScriptThing& attacker, bool always_block) const
{
    CThing* p = entity.GetPThing();
    CThing* p_attacker = attacker.GetPThing();
    if (IS_THING_ALIVE(p) && IS_THING_ALIVE(p_attacker)) {
        CTCCombat* combat;
        if (p->GetTC(&combat)) {
            if (always_block)
                combat->AddThingToAlwaysBlock(p_attacker);
            else
                combat->RemoveThingToAlwaysBlock(p_attacker);
        }
    }
}
