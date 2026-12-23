// CDefinitionManager::GetDef<CExpressionDef>(const CCharString& name, CDefPointer<const CExpressionDef>* out) const
// Leaf: ??$GetDef@VCExpressionDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCExpressionDef@@@@@Z
// The row alone. The body is the shared
//   header's size-mode opt-in; the file-local address helper emits its pick-any copy, as the landed 0074f7d0 does for GetSubDef.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
class CExpressionDef;

namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT; never called)
typedef bool (CDefinitionManager::*GetDefCExpressionDefPtr)(const CCharString&, CDefPointer<const CExpressionDef>*) const;
GetDefCExpressionDefPtr AddressOfGetDefCExpressionDef() { return &CDefinitionManager::GetDef<CExpressionDef>; }
}
