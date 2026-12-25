// Leaf: ?SetActive@CEditBox@NUISystem@@UAEX_N@Z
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
