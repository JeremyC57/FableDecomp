// CTCBoastUI::RequestActivate -- ask for the boast UI to open, unless it is already requested, active or quitting
// Leaf: ?RequestActivate@CTCBoastUI@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056A860, 26 bytes (`ret` at 0x0056A879).
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb CTCBoastUI::RequestActivate (engine/CTCBoastUI.h retail branch declares it at
//   0x0056A860); the one retail call, CTCBoastingArea::OnHeroEnteringArea 0x0078281D, binds 0x0056A860 under this spelling. Was the free stand-in `CTCBoastUI_RequestActivate`
//   with a local pad model; now on the shared class header (ActivationRequested +0x2A, Active +0x18, Quitting +0x28). FableWin.pdb 0x0239F190
//   has the same spelling (Ego_r 0x005E12B0, just before Deactivate 0x005E1350, as retail 0x0056A860 before 0x0056A880).
// Selection: `inline` + the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", r16 /
//   0x008C3510 form): AllowUIToOpen 0x0056A930 inlines RequestActivate and still emits a pick-any copy, comdat_cmp IDENTICAL to this row's.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTUI
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CTCBoastUI.h"

inline void CTCBoastUI::RequestActivate()
{
    if (!ActivationRequested && !Active && !Quitting)
        ActivationRequested = true;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CTCBoastUI::*RequestActivatePtr)();
RequestActivatePtr AddressOfRequestActivate() { return &CTCBoastUI::RequestActivate; }
}
