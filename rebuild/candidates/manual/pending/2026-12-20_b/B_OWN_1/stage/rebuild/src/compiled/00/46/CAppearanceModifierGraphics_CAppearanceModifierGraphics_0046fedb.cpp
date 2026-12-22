// CAppearanceModifierGraphics::~CAppearanceModifierGraphics() -- free the Graphics array's buffer
// Leaf: ??1CAppearanceModifierGraphics@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046FEDB, 14 bytes, thiscall. Sole caller 0x0046FE80 in the landed
//   CPersistContext::Transfer<CAppearanceModifierGraphics> 0x0046FE40. Callee: free 0x00BFEA14.
// Name: FableWin.pdb ??1CAppearanceModifierGraphics@@QAE@XZ (0x01937C63); the landed caller binds this spelling.
// Respell (link-first): was the free __fastcall stand-in OnReadFinished_0046fedb(CActiveFile*).
// Form: the implicit destructor (the class has one member, CArray<CEntry> Graphics); 0x0045641A emits the same body for its member.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CAppearanceModifierGraphics.h"
#pragma optimize("s", on)
// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCAppearanceModifierGraphics(CAppearanceModifierGraphics* graphics)
{
    graphics->CAppearanceModifierGraphics::~CAppearanceModifierGraphics();
}
