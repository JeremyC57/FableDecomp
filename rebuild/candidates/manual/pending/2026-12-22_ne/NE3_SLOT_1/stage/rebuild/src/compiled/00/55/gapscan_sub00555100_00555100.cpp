// NUISystem::CMorphingSprite::SetGraphicIndex(unsigned long index) -- stores SpriteGraphicIndex (+0x198)
// Leaf: ?SetGraphicIndex@CMorphingSprite@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00555100, thiscall.
// Identity: slot 145 of the class's retail RTTI vftable 0x0124A49C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CMorphingSprite.h"

void NUISystem::CMorphingSprite::SetGraphicIndex(unsigned long index)
{
    SpriteGraphicIndex = index;
}
