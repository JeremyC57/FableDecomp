// NUISystem::CMouseCursor::Initialise() -- CSprite::Initialise(), then the component's position from the class's shared mouse position
// Leaf: ?Initialise@CMouseCursor@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055C560, 27 bytes. Slot 43 of CMouseCursor's first class table 0x0124C22C.
// Callee: CSprite::Initialise 0x0041A8D0 (called qualified). GPosition 0x013B8AD8 (Ego_r.pdb), Position +0x34.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#define FABLE_RETAIL_CMOUSECURSOR_GPOSITION
#include "engine/NUISystem_CMouseCursor.h"
namespace NUISystem {
void CMouseCursor::Initialise()
{
    CSprite::Initialise();
    Position = GPosition;
}
}
