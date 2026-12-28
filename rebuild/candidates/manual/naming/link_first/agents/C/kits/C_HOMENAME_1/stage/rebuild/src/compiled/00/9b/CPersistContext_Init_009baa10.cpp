// CPersistContext::Init(CCharString&, const CDefinitionManager*) -- save as text into a string
// Leaf: ?Init@CPersistContext@@QAEXAAVCCharString@@PBVCDefinitionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BAA10. Name: FableWin.pdb and Ego_r.pdb.
// Unit: the constructor 0x009BAE10 stands in the same .cpp and expands this function; its row includes this file.
// Layout: PDefinitionManager +0x00, UseCRCCheck +0x15, Mode +0x18, PStringToSaveTo +0x20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_STRINGSAVE
#include "fable_string.h"
#include "engine/CPersistContext.h"
void CPersistContext::Init(CCharString& string, const CDefinitionManager* definition_manager)
{
    Mode = MODE_SAVE_TEXT;
    PStringToSaveTo = &string;
    PDefinitionManager = definition_manager;
    UseCRCCheck = false;
}

CPersistContext::CPersistContext(CCharString& string)      // 0x009BAE10
{
    Init(string, 0);
}
