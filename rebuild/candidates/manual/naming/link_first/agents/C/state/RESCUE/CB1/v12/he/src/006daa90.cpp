// CDefClassBase::GetSubDef<CHeroExperienceDef>(CDefPointer<const CHeroExperienceDef>* def) const -- the experience definition that belongs to this definition
// Leaf: ??$GetSubDef@VCHeroExperienceDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroExperienceDef@@@@@Z
// Calls: CCharString(const char*, long) 0x0099EBF0, CDefinitionManager::GetPDefFromGlobalIndex 0x009ADA10.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_STATGETTYPENAME
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CHeroExperienceDef.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared member template, so that this object holds a copy that the linker may pick. Never called.
bool (CDefClassBase::* ReferenceGetSubDefCHeroExperienceDef())(CDefPointer<const CHeroExperienceDef>*) const
{
    return &CDefClassBase::GetSubDef<CHeroExperienceDef>;
}
}
