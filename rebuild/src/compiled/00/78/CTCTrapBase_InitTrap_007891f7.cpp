// CTCTrapBase::InitTrap() -- empty in the base (CTCMeleeTrap / CTCProjectileTrap override it)
// Leaf: ?InitTrap@CTCTrapBase@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007891F7, 1 byte `ret`, thiscall; no direct callers.
// Identity: slot 28 of CTCTrapBase's vtable 0x0126B7FC (slots 29-31 there are _purecall 0x00BFEA08; CTCProjectileTrap 0x0126B90C inherits
// slot 28 and overrides 29-31); the first trap virtual after CTCBase's 28 slots, InitTrap in engine/CTCTrapBase.h (declared pure there:
// a pure virtual may still have a body; retail's base vtable holds it, so the slot is not pure in retail); FableWin.pdb
// ?InitTrap@CTCTrapBase@@MAEXXZ (one PDB). Packed after BulletTimeFrameUpdate 0x007891F2 in the size-optimised trap TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"

void CTCTrapBase::InitTrap()
{
}
