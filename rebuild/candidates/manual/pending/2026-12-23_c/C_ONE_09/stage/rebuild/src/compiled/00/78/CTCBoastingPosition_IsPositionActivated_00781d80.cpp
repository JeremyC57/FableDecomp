// CTCBoastingPosition::IsPositionActivated(long& boast_index) const -- whether the position is in use; its boast index then goes into the argument
// Leaf: ?IsPositionActivated@CTCBoastingPosition@@QBE_NAAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00781D80; Ego_r.pdb and FableWin.pdb name; the caller 0x00813B80 passes a long&.
#define FABLE_RETAIL_CTCBOASTINGPOSITION_ISPOSITIONACTIVATED_ONE
#include "engine/CTCBoastingPosition.h"

bool CTCBoastingPosition::IsPositionActivated(long& boast_index) const
{
    if (PositionActivated)
        boast_index = BoastIndex;
    return PositionActivated;
}
