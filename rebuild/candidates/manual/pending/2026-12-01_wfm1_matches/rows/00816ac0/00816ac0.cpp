// Leaf: ?OnInitialActivate@CTCHitLocations@@UAEXXZ
// Flags: /Gr
// Retail-asm: 0x00816AC0. RTTI 012434E4, slot 6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHitLocationsDef.h"
#include "engine/CArmourDef.h"
#include "engine/CTCHitLocations.h"

void CTCHitLocations::OnInitialActivate()
{
    GetParentThing().PeekBaseDef().GetSubDef(&PDef);
    PDefaultHitLocation = 0;
    for (std::vector<long>::const_iterator it = PDef->HitLocations.begin();
         it != PDef->HitLocations.end(); ++it) {
        long def_ind = *it;
        CDefPointer<const CHitLocationDef> phit_loc_def;
        GetDefinitionManager().GetDef(def_ind, &phit_loc_def);
        long armour_def_index = phit_loc_def->Armour;
        CDefPointer<const CArmourDef> parmour_def;
        GetDefinitionManager().GetDef(armour_def_index, &parmour_def);
        HitLocations.push_back(std::make_pair(
            NHitLocations::CHitLocation(GetParentThing(), phit_loc_def, parmour_def),
            phit_loc_def->Priority));
    }
    for (std::vector<std::pair<NHitLocations::CHitLocation, long> >::iterator it = HitLocations.begin();
         it != HitLocations.end(); ++it)
        it->first.Init();
}
