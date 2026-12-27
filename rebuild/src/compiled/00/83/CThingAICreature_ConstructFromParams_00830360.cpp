// CThingAICreature::ConstructFromParams(long defIndex, const C3DVector& position, long creationType, const CThingAICreatureInit& init) -- creature-base construction, then the owner (for creation type 5), full health from the def, drawable flag, overriding brain name, home and work buildings and auto-placing flag from the init block
// Leaf: ?ConstructFromParams@CThingAICreature@@IAE_NJABVC3DVector@@JABVCThingAICreatureInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00830360, 305 bytes (+15 int3), `ret 10h`, bool in al.
// Callees: CThingCreatureBase::ConstructFromParams(long, const C3DVector&, long, CThingPhysical*, CThingPhysical*,
//   const CCharString&, bool) @ 0x00662880 (landed), CCharString::operator=(const CCharString&) @ 0x0099EFB0,
//   CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10
//   (CIntelligentPointer<CThingBuilding> vtable 0x01244344).
// Layout: PDB CThingAICreatureInit (0x1C): OriginalThing +0, PreviousThing +4, ScriptName +8, OverridingBrainName +0xC,
//   PlayerCharacter +0x10, Drawable +0x11, PlaceAtEndOfList +0x12, EnableCreatureAutoPlacing +0x13, HomeBuilding +0x14,
//   WorkBuilding +0x18. Retail CThing PlayerNumber +0x90, Drawable bit 1 of +0x92; CThingPhysical MaxHealth +0xB0, Health
//   +0xB4 (PDB - 0x18); CThingCreatureBase PDef +0xE0; CThingCreatureDef Health +0x50 (CThingBaseDef, PDB - 4),
//   DefaultOwner +0x11C (PDB +0x124); CThingAICreature HomeBuilding +0x168, WorkBuilding +0x170, OverridingBrainName
//   +0x190, EnableCreatureAutoPlacing bit 7 of +0x1C8.
// Shape: `MaxHealth = Health = def->Health` (`fst` then `fstp`); bit fields merged from the init bools; each building is
//   the intelligent pointer's inline operator= from a temporary built from the raw pointer (the landed 0x00836A50 model).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_CTOR
#define FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION
#define FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES
#define FABLE_RETAIL_CTHINGAICREATURE_CONSTRUCT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingCreatureDef.h"

bool CThingAICreature::ConstructFromParams(long defIndex, const C3DVector& position, long creationType,
                                           const CThingAICreatureInit& init)
{
    if (CThingCreatureBase::ConstructFromParams(defIndex, position, creationType, init.OriginalThing, init.PreviousThing,
                                                init.ScriptName, init.PlaceAtEndOfList)) {
        if (creationType == 5)
            PlayerNumber = (signed char)PDef->DefaultOwner;
        MaxHealth = Health = PDef->Health;
        Drawable = init.Drawable;
        OverridingBrainName = init.OverridingBrainName;
        HomeBuilding = CIntelligentPointer<CThingBuilding>(init.HomeBuilding);
        WorkBuilding = CIntelligentPointer<CThingBuilding>(init.WorkBuilding);
        EnableCreatureAutoPlacing = init.EnableCreatureAutoPlacing;
        return true;
    }
    return false;
}