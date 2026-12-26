// CAppearanceModifierDef::CAppearanceModifierDef() -- base CSubDefClassBase(), this vtable, then 6 members zeroed
// Leaf: ??0CAppearanceModifierDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004546AF, 38 bytes.
// Name: Ego_r.pdb 0x0045A6EF, FableWin.pdb 0x01937823. It stores the class table 0x012330DC (RTTI name CAppearanceModifierDef).
// Class: engine/CAppearanceModifierDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004563E8, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CAPPEARANCEMODIFIERGRAPHICS_INLINE_CTOR   // 0x0046FECE
#define FABLE_RETAIL_HERO_HIDDEN_MATERIALS
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAppearanceModifierDef.h"
#pragma optimize("s", on)

// 0x0046FECE, written behind the pragma: retail's copy is compiled for size.
inline CAppearanceModifierGraphics::CAppearanceModifierGraphics()
{
}

CAppearanceModifierDef::CAppearanceModifierDef()
{
}
// Shape: the setting at the end of the unit counts for the members of ~vector<CCharString> 0x00414EA0, which Fable.exe has compiled for speed.
#pragma optimize("", on)
