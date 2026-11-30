// NUISystem::CClickable::Initialise() -- the hoverable base's initialisation, then the last input time starts at the component's time
// Leaf: ?Initialise@CClickable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055AC90, 19 bytes, `ret` (vtable slot 43 of CClickable 0x0124BD2C; CNavButton 0x0124B04C
//   inherits it). `push esi ; mov esi,ecx ; call 0x0055B880 ; mov eax,[esi+30h] ; mov [esi+190h],eax ; pop esi ; ret`.
// Callee: NUISystem::CHoverable::Initialise 0x0055B880 (the base call, a one-jump body).
// NF559 (2026-11-30, NF556-4 reopened R499-2 row; NF557-1 / NF556-1): onto engine/NUISystem_CClickable.h (CClickable::Initialise declared
//   virtual; CComponent::Time +0x30 and CClickable::LastInputTime +0x190 by the clang MS-ABI layout of the header, both float); Ego_r.pdb /
//   FableWin.pdb ?Initialise@CClickable@NUISystem@@UAEXXZ (also tabled here from 0x0053D190). The base call now binds FableWin.pdb
//   ?Initialise@CHoverable@NUISystem@@UAEXXZ to 0x0055B880 (was the row's stand-in ?base_init@FableClickable_0055ac90@@QAIXXZ).
//   Second check (NF542-2): the FableWin twin 0x022B9990 calls ?Initialise@CHoverable@NUISystem@@UAEXXZ first, as retail. Was the extern "C"
//   stand-in FableClickableInit_0055ac90 on a row-local model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::Initialise()
{
    CHoverable::Initialise();
    LastInputTime = Time;
}
}
