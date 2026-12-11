// Leaf: ?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ
#define FABLE_RETAIL_CMOUSECURSOR_GETSIZE_PASS32
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CManager.h"
#include "engine/C2DBoxI.h"

#include "engine/NUISystem_CMouseCursor.h"

namespace NUISystem {
C2DVector CMouseCursor::GetSize() const
{
    C2DVector size = CSprite::GetSize();
    size.X = CManager::GetInstance()->GetUIScale().X * size.X;
    size.Y = CManager::GetInstance()->GetUIScale().Y * size.Y;
    return size;
}
}
