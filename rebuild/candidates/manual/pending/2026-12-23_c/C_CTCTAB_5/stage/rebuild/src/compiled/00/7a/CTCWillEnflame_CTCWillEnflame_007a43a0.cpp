// CTCWillEnflame::CTCWillEnflame(CThing& parent) -- constructor: cleared flags and spell level, empty item and target pointers; marks the owner's enflame ability as the current one, fetches the enflame def and the owner's level of the ability
// Leaf: ??0CTCWillEnflame@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A43A0, 281 bytes, `ret 4`; vtable 0x0126C824.
// TU: the destructor 0x007A4310 is in the same file. Only then the deleting destructor 0x007A50F0 beside the class table takes it in line, as Fable.exe has it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_DIVINE_WRATH_CTOR_PASS28
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CSpecialAbilitiesEnflameDef.h"
#include "engine/CTCWillEnflame.h"

CTCWillEnflame::CTCWillEnflame(CThing& parent)
    : CTCBase(parent), EnflameActionInitialised(false), Released(false), SpellLevel(0), PItemRemoved(0),
      IsZTargetting(false), PTarget(0)
{
    CTCSpecialAbilities* special_abilities;
    if (GetParentThing().GetTC(&special_abilities))
        special_abilities->LockAbilitiyMutex(HERO_ABILITY_ENFLAME_SPELL);
    long def_index;
    {
        CCharString def_name("SPECIAL_ABILITIES_ENFLAME_DEF");
        def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(def_name, 1);
    }
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    const CTCInventoryAbilities* inventory_abilities;
    if (GetParentThing().PeekTC(&inventory_abilities))
        SpellLevel = inventory_abilities->GetAbilityLevel(HERO_ABILITY_ENFLAME_SPELL);
}

// 0x007A4310: destroys PTarget and PItemRemoved, releases PDef, then ~CTCBase
CTCWillEnflame::~CTCWillEnflame()
{
}
