// NUISystem::CMorphingSprite::Initialise() -- CSprite::Initialise(), then forget the sprite's own graphic index
// Leaf: ?Initialise@CMorphingSprite@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005540F0, 20 bytes. Slot 43 of CMorphingSprite's first class table 0x0124A49C (RTTI .?AVCMorphingSprite@NUISystem@@).
// Callee: CSprite::Initialise 0x0041A8D0 (called qualified). SpriteGraphicIndex +0x198: Ego_r.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMorphingSprite.h"
namespace NUISystem {
void CMorphingSprite::Initialise()
{
    CSprite::Initialise();
    SpriteGraphicIndex = 0;
}
}
