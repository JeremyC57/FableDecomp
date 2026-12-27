// CStartupDefinitionManager::CStartupDefinitionManager(const CWideString&) -- the definition manager with the empty error callback
// Leaf: ??0CStartupDefinitionManager@@QAE@ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00433693, 29 bytes, thiscall, `ret 4`; stores the class table 0x0123117C (RTTI: CDefinitionManager, CResourceList).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callees: CDefinitionManager::CDefinitionManager 0x009B0470; its second argument is ErrorCallback 0x0043368C.
// Shape: the argument is pushed from its stack slot, the code of a size-optimised file: #pragma optimize("s", on).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_CTOR
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER_HP7_DECLS
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER_VTABLE
#include "fable_string.h"
#include "engine/CStartupDefinitionManager.h"

CStartupDefinitionManager::CStartupDefinitionManager(const CWideString& definitionsFile)
    : CDefinitionManager(definitionsFile, ErrorCallback)
{
}
