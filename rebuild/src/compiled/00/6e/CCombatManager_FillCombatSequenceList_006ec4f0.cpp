// CCombatManager::FillCombatSequenceList: appends one generic combat sequence per sequence definition of the attacker's combat type,
// then one sequence per registered sequence name.
// Leaf: ?FillCombatSequenceList@CCombatManager@@ABEXAAVCThingCreatureBase@@0AAV?$vector@V?$CCountedPointer@VCCombatSequenceBase@@@@V?$allocator@V?$CCountedPointer@VCCombatSequenceBase@@@@@std@@@std@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATTYPE
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CCOMBATMANAGER_FILLCOMBATSEQUENCELIST
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include <new>
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CCombatSequenceDef.h"
#include "engine/CDefString.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCombatSequenceGeneric.h"
#include "engine/CCombatManager.h"

inline CCombatSequenceGeneric::CCombatSequenceGeneric(CThingCreatureBase& creature, CThingCreatureBase& target, CDefPointer<const CCombatSequenceDef>& def)
    : CCombatSequenceBase(creature, target), Def(def)
{
}

void CCombatManager::FillCombatSequenceList(CThingCreatureBase& attacker, CThingCreatureBase& defender,
                                            std::vector<CCountedPointer<CCombatSequenceBase> >& sequences) const
{
    if (attacker.GetType() == 2)
        return;
    const CCombatTypeDef& type_def = attacker.GetCombatTypeDef();
    if (type_def.CombatSequence.empty() && type_def.CombatSequenceDef.empty())
        DisplayCombatTrace("WARNING : No combat sequences registered for this combat type - in creature " + static_cast<const CThing&>(attacker).GetDefName().GetString());
    for (std::vector<long>::const_iterator it = type_def.CombatSequenceDef.begin(); it != type_def.CombatSequenceDef.end(); ++it) {
        CDefPointer<const CCombatSequenceDef> sequence_def;
        World.PeekDefinitionManager().GetDef(*it, &sequence_def);
        CCombatSequenceGeneric* sequence = new CCombatSequenceGeneric(attacker, defender, sequence_def);
        sequence->OnCreateSpecial(RegisteredCombatSequences);
        sequences.push_back(CCountedPointer<CCombatSequenceBase>(sequence));
    }
    for (std::vector<CCharString>::const_iterator name = type_def.CombatSequence.begin(); name != type_def.CombatSequence.end(); ++name) {
        if (*name == "")
            break;
        std::map<CCharString, CCombatSequenceBase* (FABLE_FASTCALL*)(CThingCreatureBase&, CThingCreatureBase&)>::const_iterator found =
            RegisteredCombatSequences.find(*name);
        if (found == RegisteredCombatSequences.end())
            continue;
        CCombatSequenceBase* (FABLE_FASTCALL* creator)(CThingCreatureBase&, CThingCreatureBase&) = found->second;
        sequences.push_back(CCountedPointer<CCombatSequenceBase>(creator(attacker, defender)));
        sequences.back()->OnCreate();
    }
}
