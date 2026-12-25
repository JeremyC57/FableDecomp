// Leaf: ?GetTextComponent@CEditBox@NUISystem@@UAEPAVCComponent@2@XZ
#include "engine/NUISystem_CEditBox.h"
namespace NUISystem {
CComponent* CEditBox::GetTextComponent()
{
    for (unsigned long i = 0; i != Children.size(); ++i) {
        if (Children[i]->GetType() == 6)
            return Children[i].Data;
    }
    return 0;
}
}
