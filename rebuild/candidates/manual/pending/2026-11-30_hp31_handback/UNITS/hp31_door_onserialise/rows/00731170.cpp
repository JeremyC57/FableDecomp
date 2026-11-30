// CTCDoor::OnSerialise(CPersistContext& context, bool fullState) -- persist "Open" (and, for a full transfer, "OldOpen"), then re-open a door that was saved open
// Leaf: ?OnSerialise@CTCDoor@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00731170, length 95 bytes.
// Identity: CTCDoor vtable 0x01266DE4 slot 1 (rtti-vtables-full: this address in that one slot only), the CTCBase::OnSerialise
// override; Ego_r.pdb / FableWin.pdb ?OnSerialise@CTCDoor@@UAEXAAVCPersistContext@@_N@Z.
// Callees: CPersistContext::Transfer<bool>(const char*, bool&, const bool&) @ 0x004045C0 (manifest label
// Transfer<signed char>, a byte-identical instance); CTCDoor::Open(bool) @ 0x00730C00 (Ego_r.pdb / FableWin.pdb ?Open@CTCDoor@@IAEX_N@Z,
// protected, declared by FABLE_RETAIL_CTCDOOR_OPENCLOSE; the spelling 0x007310C0 already binds). Literals: "Open" @ 0x01266E74,
// "OldOpen" @ 0x01266E6C.
// Shape (HP31, 2026-11-30): the retail polymorphic class (FABLE_RETAIL_CTCDOOR, CTCBase base) with the HP31 override declarations;
// engine/CTCDoor.h (PDB): CurrentOpen +0x10, OldOpen +0x11. PDB CPersistContext: Mode (EMode) +0x18.
// The first default is a `false` temporary in the high byte of the `push ecx` frame slot
// (`lea eax,[esp+0Fh]` + the late `mov byte ptr [esp+1Bh],0`), the second default is CurrentOpen itself
// (its address in esi is pushed again); the context register ebx is recycled for the Mode load and
// both mode tests are against that one register before the CurrentOpen byte test.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_OPENCLOSE
#define FABLE_RETAIL_CTCDOOR_HP31_DECLS
#include "engine/CTCDoor.h"

class CPersistContext { public:
    unsigned char _pad[0x18];                               // PDefinitionManager .. Finished
    long          Mode;                                     // +0x18 EMode
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0
};

void CTCDoor::OnSerialise(CPersistContext& context, bool fullState)
{
    context.Transfer("Open", CurrentOpen, false);
    if (fullState) {
        context.Transfer("OldOpen", OldOpen, CurrentOpen);
        if (context.Mode != 1 && context.Mode != 3 && CurrentOpen)
            Open(false);
    }
}
