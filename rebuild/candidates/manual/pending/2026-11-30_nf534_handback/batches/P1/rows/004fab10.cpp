// Port (NF534 P6, 2026-11-30): the row-local C2DBoxI / C2DPointI views move onto engine/C2DBoxI.h (FABLE_RETAIL_UPDATE_NEAREST_INTERESTING declares
// Leaf: ?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z
//   the out-of-line member; landed siblings 0x00434740 / 0x0049C810 include the header); self ?ContainsPoint@C2DBoxI@@QBEHPBUC2DPointI@@@Z ->
//   Ego_r / FableWin ?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z (reference, bool). Upper bounds excluded on both axes.
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#include "engine/C2DBoxI.h"

bool C2DBoxI::ContainsPoint(const C2DCoordI& point) const
{
    return point.X >= TLX && point.X < BRX && point.Y >= TLY && point.Y < BRY;
}
