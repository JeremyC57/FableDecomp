// CTCTrapBase::IsClosed() const -- the trap opener is not active
// Leaf: ?IsClosed@CTCTrapBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00787C23. TrapOpener.Active is the byte at +0x38.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"

bool CTCTrapBase::IsClosed() const
{
    return !TrapOpener.Active;
}
