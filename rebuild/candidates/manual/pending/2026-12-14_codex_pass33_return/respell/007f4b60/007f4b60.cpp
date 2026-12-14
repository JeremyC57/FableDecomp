// Leaf: ?GetNPCNameAndFullTitle@CTCHasName@@QAE?AVCWideString@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASNAME_NPCSHORTNAME
#define FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27
#define FABLE_RETAIL_CHASNAMEDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#include "fable_string.h"
#include "engine/CHasNameDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHasName.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"

CWideString CTCHasName::GetNPCNameAndFullTitle()
{
    CWideString name = GetNPCShortName();
    const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
    if (text_bank.EntryExists(PDef->Occupation)) {
        CWideString title = text_bank.GetPTextEntry(PDef->Occupation, true)->GetText();
        CWideString full_title = name + L" - " + title;
        return full_title;
    }
    if (name.GetLength() > 0)
        return name;
    return CWideString(L"Missing text tag");
}
