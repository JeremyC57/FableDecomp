// Leaf: ?GFROR13@@YIJK@Z
// Flags: /O2 /Oy /W3
#include "rebuild_abi.h"
#include "engine/GFROR13.h"
// Retail-asm: shared GF_ROR13 covers the stack-home rotate. The portable
// twin is also checked against the same 32-bit reference.
inline long FABLE_FASTCALL GFROR13(unsigned long value)
{
    GF_ROR13(value);
    return static_cast<long>(value);
}

// Fidelity: scaffolding, not retail. Only retain this inline function's address.
namespace {
typedef long (FABLE_FASTCALL *Rotate)(unsigned long);
Rotate RotateAddress() { return &GFROR13; }
}
