// Leaf: ?ProcessEvent@CEditBox@NUISystem@@UAEXW4EEvent@2@@Z
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CEditBox::ProcessEvent(EEvent event)
{
    if (Active) {
        if (event == (EEvent)0x22)
            AddCharacter(CManager::GetInstance()->GetKeyPressed());
        else if (event == (EEvent)0x21)
            KeyPressed(CManager::GetInstance()->GetKeyPressed());
    }
}
}
