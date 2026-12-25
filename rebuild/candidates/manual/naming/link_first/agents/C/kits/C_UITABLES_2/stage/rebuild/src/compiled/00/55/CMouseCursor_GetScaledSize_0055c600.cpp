// NUISystem::CMouseCursor::GetSize() const -- the sprite size with each axis multiplied by the front-end UI scale
// Leaf: ?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C600, length 80 bytes.
// Identity: slot 23 of the NUISystem::CMouseCursor vtable 0x0124C22C, and in no other table; Ego_r.pdb / FableWin.pdb
//   ?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ.
// Callees: CSprite::GetSize() const 0x0041A850, CManager::GetInstance 0x0041E5F2 (__fastcall, no arguments), CManager::GetUIScale() const 0x0041CF47.
// Shape: 16 bytes of frame = the size local and the scale temporary; each axis is `scale * size` (`fld size ; fmul [scale]`), the X product stored back
//   to the local and the Y product left on the FPU stack and written straight into the result.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#include "engine/NUISystem_CMouseCursor.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
C2DVector CMouseCursor::GetSize() const
{
    C2DVector size = CSprite::GetSize();
    size.X = CManager::GetInstance()->GetUIScale().X * size.X;
    size.Y = CManager::GetInstance()->GetUIScale().Y * size.Y;
    return size;
}
}
