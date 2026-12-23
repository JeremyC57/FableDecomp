// CThingAICreature::OnCreate() -- creature-base create, def initialisation and validation, default weapons; then suspend the AI when the creature has no brain def or its brain def is BRAIN_NULL
// Leaf: ?OnCreate@CThingAICreature@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00833A70, 299 bytes (+5 int3), virtual, `ret`, bool in al.
// Callees: CThingCreatureBase::OnCreate @ 0x00666310, CThingAICreature::InitialiseFromDef @ 0x008338D0,
//   CThingPhysical::ValidateInitialisation @ 0x006A4D60, CThingCreatureBase::CreateDefaultWeapons @ 0x00664680,
//   CThing::GetDefinitionManager @ 0x004C7990, CDefinitionManager::GetDef<CBrainDef>(long, CDefPointer*) @ 0x0079BD80,
//   the brain def's virtual GetInstantiationName
//   (slot 10, +0x28; CDefString by value), CDefString::operator==(const char*) @ 0x005B3440 ("BRAIN_NULL" @ 0x01272AE0),
//   the Suspenders set's insert_unique @ 0x00835560 (as in SuspendAI 0x00833A10), the def's virtual
//   slot 1 (+4) at a zero count.
// Layout: retail CThingCreatureBase PDef +0xE0 and IsShowingDebugInfo bit 0 of +0x15E (the landed ctor 0x00666090);
//   CThingCreatureDef BrainDef +0xE8 (PDB +0xF0); CThingAICreature AISuspended bit 1 of +0x1C8, Suspenders +0x1CC
//   (the landed OnLevelUnload 0x00833BA0 model).
// Shape: the brain def is a CDefPointer local filled by GetDef, whose body is in view (its address does not escape, so the
//   inline AddSuspender(0) key reuses its frame word); dereferencing it drops the release's null test (`dec [edi+4]`)
//   and the no-def arm needs no release at all; each arm returns true through its own tail; both
//   failures share the final `return false`; the GetDef argument goes through an inline const GetCreatureDef()
//   accessor (BrainDef reloaded after the test, as in InitialiseFromDef 0x008338D0).
// Model: the shared headers of the classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_CTHINGAICREATURE_INITFROMDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGAICREATURE_ONCREATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATEDEFAULTWEAPONS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCREATE
#define FABLE_RETAIL_CTHINGPHYSICAL_VALIDATEINITIALISATION
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingCreatureBase.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBrainDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CThingAICreature.h"

bool CThingAICreature::OnCreate()
{
    if (CThingCreatureBase::OnCreate()) {
        InitialiseFromDef();
        IsShowingDebugInfo = false;
        if (ValidateInitialisation()) {
            CreateDefaultWeapons();
            if (PDef->BrainDef > 0) {
                CDefPointer<const CBrainDef> brain_def;
                PeekDefinitionManager().GetDef(PeekDefinition().BrainDef, &brain_def);
                if (brain_def->GetInstantiationName() == "BRAIN_NULL")
                    SuspendAI(true, 0);
            } else
                SuspendAI(true, 0);
            return true;
        }
    }
    return false;
}
