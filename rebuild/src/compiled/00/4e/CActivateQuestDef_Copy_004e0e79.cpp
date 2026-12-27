// CActivateQuestDef::Copy(const CDefClassBase* other) -- copy every member of another CActivateQuestDef
// Leaf: ?Copy@CActivateQuestDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0E79.
// Name: slot 19 of the class table 0x0123C7F4; Ego_r.pdb 0x004FA00F, FableWin.pdb 0x01BB11CD.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CACTIVATEQUESTDEF
#define FABLE_RETAIL_CACTIVATEQUESTDEF_RTTI_DECLS
#define FABLE_RETAIL_CACTIVATEQUESTDEF_ALLOC
#define FABLE_RETAIL_CACTIVATEQUESTDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CActivateQuestDef.h"
#pragma optimize("s", on)

void CActivateQuestDef::Copy(const CDefClassBase* other)
{
    const CActivateQuestDef& source = *(const CActivateQuestDef*)other;
    CDefClassBase::operator=(source);
    ScriptName = source.ScriptName;
    LoadResources = source.LoadResources;
}
