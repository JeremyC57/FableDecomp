// Leaf: ?Initialise@CMouseCursor@NUISystem@@UAEXXZ
// NUISystem::CMouseCursor::Initialise() -- the sprite's Initialise (0x0041A8D0), then the component's position (+0x34, +0x38) taken from the cursor's static position (0x013B8AD8)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C560, length 27 bytes; slot 43 of the class table 0x0124C22C.
// Callees: CSprite::Initialise @ 0x0041A8D0. Data: GPosition @ 0x013B8AD8 (one PDB, protected static). Shape: `this` in esi, the two words copied through eax / ecx, `ret`.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOUSECURSOR_VTABLE
#define FABLE_RETAIL_CMOUSECURSOR_GPOSITION
#include "engine/NUISystem_CMouseCursor.h"

void NUISystem::CMouseCursor::Initialise()
{
    CSprite::Initialise();
    Position = GPosition;
}
