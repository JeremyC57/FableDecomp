// NUISystem::CEditBox::SetActive(bool) -- turn the edit box on or off, with the class's one flag for "an edit box is active" and the input-method window
//   that belongs to it.
// Leaf: ?SetActive@CEditBox@NUISystem@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005401B0; slot 148 of the text component is CText::GetTextWindow, which returns C2DBoxF&.
// Layout: Active +0x178 and UsesIME +0x17A (Ego_r.pdb +0x1B8 / +0x1BA less 0x40). IsAnEditBoxActive is the class static 0x013B8AB0
//   (?IsAnEditBoxActive@CEditBox@NUISystem@@2_NA, both PDBs).
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIME
#define FABLE_RETAIL_CIME_EDITBOX
#define FABLE_RETAIL_CEDITBOX_ISANEDITBOXACTIVE
#define FABLE_RETAIL_CTEXT_WINDOW_SLOTS
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CText.h"
#include "fable_ime.h"
namespace NUISystem {
void CEditBox::SetActive(bool active)
{
    Active = active;
    IsAnEditBoxActive = active;
    if (active && UsesIME) {
        CText* text = (CText*)GetTextComponent();
        C2DVector position = text->GetTargetRelativeRenderPosition();
        C2DVector size(text->GetTextWindow().BRX * text->GetTargetRelativeRenderZoom().X, text->GetTextWindow().BRY * text->GetTargetRelativeRenderZoom().Y);
        CIME::Get().Enable(true);
        CIME::Get().SetEditBoxRegion((long)position.X, (long)position.Y, (long)size.X, (long)size.Y);
        CIME::Get().SetEditBox(this);
    } else {
        CIME::Get().Enable(false);
    }
    UpdateDisplayText();
}
}
