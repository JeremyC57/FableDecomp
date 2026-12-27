// CGameScriptInterface::GiveThingBestEnemyTarget(const CScriptThing&, const CScriptThing&) const -- a script chooses the target of a thing, which becomes its enemy; a creature thinks again when the target is a new one
// Leaf: ?GiveThingBestEnemyTarget@CGameScriptInterface@@UBEXABVCScriptThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A0260, slot 451 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE
#define FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTCENEMY_ADDENEMYTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGAICREATURE_REGIONLOAD
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CTCEnemy.h"
#include "engine/CThingAICreature.h"

void CGameScriptInterface::GiveThingBestEnemyTarget(const CScriptThing& thing, const CScriptThing& target) const
{
    if (thing.IsAlive()) {
        CThing* previous_target = 0;
        CTCTargetingAI* targeting;
        if (thing.GetPThing()->GetTCOfLeafType(&targeting)) {
            previous_target = targeting->GetPBestEnemyCreatureForAttack();
            if (target.IsAlive() && (target.GetPThing()->GetTypeFlags() & 8))
                targeting->SetScriptTargetOverride(static_cast<CThingCreatureBase*>(target.GetPThing()));
            else
                targeting->SetScriptTargetOverride(0);
        }
        if (target.IsAlive()) {
            CTCEnemy* enemy;
            if (thing.GetPThing()->GetTC(&enemy))
                enemy->AddEnemyThing(target.GetPThing());
        }
        if (previous_target != target.GetPThing() && thing.GetPThing()->GetType() == CThingAICreature::StatGetType())
            static_cast<CThingAICreature*>(thing.GetPThing())->ForceAIReset();
    }
}
