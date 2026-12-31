// CDefinitionManager::GetDef<CMessageEventDef>(const CCharString&, CDefPointer<const CMessageEventDef>*) const -- look the def up by its instantiation name and hand it out
// Leaf: ??$GetDef@VCMessageEventDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCMessageEventDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007923C0, 104 bytes.
// Callee: GetPDefFromInstantiationName 0x009ADA40.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
class CMessageEventDef;
template bool CDefinitionManager::GetDef<CMessageEventDef>(const CCharString&, CDefPointer<const CMessageEventDef>*) const;
