// CAppearanceModifierGraphics::CAppearanceModifierGraphics() -- an empty Graphics array (its three pointers zeroed); returns this
// Leaf: ??0CAppearanceModifierGraphics@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046FECE, 13 bytes, thiscall. Sole caller 0x0046FE56 in the landed
//   CPersistContext::Transfer<CAppearanceModifierGraphics> 0x0046FE40 (the traits object's 12-byte DefaultVal).
// Name: FableWin.pdb ??0CAppearanceModifierGraphics@@QAE@XZ (0x01937898); the landed caller binds this spelling. Ego_r.pdb layout:
//   CAppearanceModifierGraphics = { CArray<CEntry> Graphics }, 12 bytes in retail.
// Respell (link-first, LINK_OWN_NAMES): was ??0CIndexBuffer@@QAE@XZ on a row-local three-word class; that name is 0x00AC1EC0's.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME
#include "engine/CAppearanceModifierGraphics.h"
#pragma optimize("s", on)
CAppearanceModifierGraphics::CAppearanceModifierGraphics()
{
}
