// CTCTrapBase::IsOpen() const -- the trap is open when its fade is
// Leaf: ?IsOpen@CTCTrapBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787C1B. Name: FableWin.pdb and Ego_r.pdb.
// Callee: CFadeInFadeOutBase::IsOpen 0x0048DA30, as a jump.
// Layout: TrapOpener +0x38.
// Size mode: 0x00787C1B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#include "engine/CRGBColour.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"
bool CTCTrapBase::IsOpen() const
{
    return TrapOpener.IsOpen();
}
