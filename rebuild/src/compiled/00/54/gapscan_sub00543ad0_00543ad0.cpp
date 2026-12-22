// NUISystem::CIconText::GetFont() -- the font pointer PFont (+0x164) by reference
// Leaf: ?GetFont@CIconText@NUISystem@@UAEAAV?$CCountedPointer@VCFontBank@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543AD0, 7 bytes, thiscall: `lea eax,[ecx+164h] ; ret`.
// Identity: slot 146 of CIconText's vftable 0x012470CC, its only reference (between SetValue and SetTextWindow 0x00543AE0).
// Name: Ego_r.pdb and FableWin.pdb. Was the shared stand-in ?GetAddr@T@@QAEPAUSub@@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

CCountedPointer<CFontBank>& NUISystem::CIconText::GetFont()
{
    return PFont;
}
