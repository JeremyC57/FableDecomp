// NUISystem::CMorphingSprite::Initialise() -- the sprite's Initialise, then the sprite's graphic index cleared
// Leaf: ?Initialise@CMorphingSprite@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005540F0: push esi; mov esi,ecx; call base; mov [esi+0x198],0; pop esi; ret
// Name: Ego_r.pdb and FableWin.pdb; member SpriteGraphicIndex (+0x198) from the shared header.
// Callee: CSprite::Initialise @ 0x0041A8D0.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMorphingSprite.h"

void NUISystem::CMorphingSprite::Initialise()
{
    CSprite::Initialise();
    SpriteGraphicIndex = 0;
}
