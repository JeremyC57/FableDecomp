// NUISystem::CEditBox::GetTextComponent() -- the first child component whose GetType() answers 6 (text), else null.
// Leaf: ?GetTextComponent@CEditBox@NUISystem@@UAEPAVCComponent@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005402C0, 91 bytes.
// Callees: virtual slot 65 GetType (+0x104) of each component.
// Shape: the vector of 8-byte counted pointers at +0xb0 is indexed; the count is `(last - first) / 8` re-derived from the members every pass (`sar
//   eax,3`), the empty test is `test eax,0FFFFFFF8h` on the raw byte difference; the loop head is aligned with `lea ecx,[ecx]`; the hit returns the entry
//   re-read through the index.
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
