#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_ISABILITYVALID
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CDEFSTRINGTABLE
// Leaf: ?UpdateUsableMeleeCombatAbilities@CTCCombat@@AAEXXZ
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF346: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_FLOURISH
#define FABLE_RETAIL_CTCCOMBAT_ABILITYLIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CTCCombat.h"

void CTCCombat::UpdateUsableMeleeCombatAbilities()
{
    UsableAbilityList.clear();
    for (std::vector<CDefPointer<const CMeleeCombatAbilityDef> >::iterator it = AbilityList.begin(); it != AbilityList.end(); ++it) {
        const CDefPointer<const CMeleeCombatAbilityDef> ability(*it);
        CThing* parent = ParentThing;
        if (ability->IsAbilityValid(*parent))
            UsableAbilityList.push_back(ability);
    }
}
