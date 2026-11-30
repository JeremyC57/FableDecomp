// CTCGuard::HasFrameUpdate() const -- a guard always wants frame updates
// Leaf: ?HasFrameUpdate@CTCGuard@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5010: mov al,1 ; ret (3 bytes).
// Identity: CTCGuard vtable 0x0126D80C slot 8 (rtti-vtables-full: this address in that one slot only), the CTCBase::HasFrameUpdate
// override (engine/CTCBase.h slot 8); FableWin.pdb ?HasFrameUpdate@CTCGuard@@UBE_NXZ (one PDB set: used as proven, owner 2026-11-30).
// Shape (HP31, 2026-11-30): onto engine/CTCGuard.h (retail CTCBase) with the HP31 override declaration (was a row-local stand-in T::Get).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGUARD_HP31_DECLS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCGuard.h"

bool CTCGuard::HasFrameUpdate() const
{
    return true;
}
