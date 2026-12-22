// NUISystem::CIconText::GetValue() -- the text (+0x15C) by reference
// Leaf: ?GetValue@CIconText@NUISystem@@UAEABVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543AC0, 7 bytes, thiscall: `lea eax,[ecx+15Ch] ; ret`.
// Identity: slot 142 of CIconText's vftable 0x012470CC, its only reference (the slot before the three SetValue overloads).
// Name: Ego_r.pdb and FableWin.pdb. Was the shared stand-in ?GetAddr@T@@QAEPAUSub@@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

const CWideString& NUISystem::CIconText::GetValue()
{
    return Text;
}
