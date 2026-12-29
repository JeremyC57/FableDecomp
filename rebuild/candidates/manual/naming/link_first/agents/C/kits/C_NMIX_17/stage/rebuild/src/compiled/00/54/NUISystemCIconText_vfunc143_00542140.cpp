// NUISystem::CIconText::SetValue(unsigned long id) -- show the text entry with this number
// Leaf: ?SetValue@CIconText@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00542140. Identity: slot 143 of the NUISystem::CIconText vtable 0x012470CC; Ego_r.pdb / FableWin.pdb spell the function as above.
// Globals: CWideString::NullString 0x013BCA24; CMainGameComponent::PMainGameComponent 0x013B86A0, read through Get(), its text bank (+0x14) through GetTextBank();
//   CNewFrontendGameComponent::m_pNewFrontendGameComponent 0x013B871C, its text bank (+0x60) likewise (Ego_r.pdb / FableWin.pdb, as in 0x0054FBC0).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/CNewFrontendGameComponent.h"
#include "engine/NUISystem_CIconText.h"

namespace NUISystem {
void CIconText::SetValue(unsigned long id)
{
    if (id > 0 && CMainGameComponent::Get()) {
        if (CMainGameComponent::Get()->GetTextBank().GetTextInfo(id) && !CMainGameComponent::Get()->GetTextBank().GetPTextEntry(id, true).IsNull())
            Text = CMainGameComponent::Get()->GetTextBank().GetPTextEntry(id, true)->GetText();
        else
            Text = CWideString::NullString;
    }
    else if (id > 0 && CNewFrontendGameComponent::Get()) {
        if (CNewFrontendGameComponent::Get()->GetTextBank().GetTextInfo(id) && !CNewFrontendGameComponent::Get()->GetTextBank().GetPTextEntry(id, true).IsNull())
            Text = CNewFrontendGameComponent::Get()->GetTextBank().GetPTextEntry(id, true)->GetText();
        else
            Text = CWideString::NullString;
    }
    else
        Text = CWideString::NullString;
    InitIcons();
}
}
