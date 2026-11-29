// CInputProcessConsole::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- make the global console on first use (counted pointer at 0x013CAA40, a 0x9c-byte CConsole), hand it the event and mark the processed input handled when it took it
// Leaf: ?ProcessInput@CInputProcessConsole@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// NF478 (r467b, NAME_FIXES_QUEUE nf477, 2026-11-26): was the non-virtual ?ProcessInput@CInputProcessConsole@@QAE... on a local class
//   model; respelt onto engine/CInputProcessConsole.h FABLE_RETAIL_INPUTPROCESS_VTABLE (Ego_r.pdb / FableWin.pdb public virtual, retail
//   vftable slot 4), so the family vftables 0x00488D10 emits name this row. The base queries come from the retail view of
//   engine/CInputProcessGameBase.h (the same PDB spellings; this row calls none). No body change.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00687F80, length 80 bytes. Vtable 0x01237F24 slot 4 (CInputProcessConsole); `this` is unused.
// Callees (through the inline CTBaseSingleton<CConsole>::Get): operator new @ 0x00BFEA1A (__cdecl, `add esp,4`), CConsole::CConsole @ 0x009ECD80 (vtable 0x0129C600; null-checked
// placement), CCountedPointer<CConsole>::Reset @ 0x00413520, CConsole::ProcessInput(const CInputEvent&) @ 0x009EA530 (the stub
// `xor al,al ; ret 4`; the label "CThingFilter_IsUnconscious::operator()" is propagated), CProcessedInput::SetAsPerformedEvent @ 0x00A0D390
// (NoGameEvents = 0, Type = 2; labelled "CWomanToAttract::Init"). Shape: the global's object word is tested, the `new` result
// null-tested around the constructor, then `Reset`; the console pointer is re-read into ecx after the event is loaded.
class CInputEvent;
class CProcessedInput { public:
    void SetAsPerformedEvent();                              // 0x00A0D390 (Ego_r 0x00B74CA0 + FableWin 0x0318F830 ?SetAsPerformedEvent@CProcessedInput@@QAEXXZ; NF33, was SetAsPerformedEvent)
};
class CConsole { public:                                   // vtable 0x0129C600, 0x9c bytes
    virtual void v00();
    unsigned char _body[0x98];
    CConsole();                                     // 0x009ECD80
    bool ProcessInput(const CInputEvent& event);    // 0x009EA530
};
// NF507 (F506-4 pilot, R481-1): the console is CTBaseSingleton<CConsole>'s private static PClass (0x013CAA40, the initializer TUs
// 0x012241C0 / 0x0122A900 define it) read through the header's inline Get (`if (PClass.IsNull()) PClass.Reset(new T); return *PClass;`),
// which this TU expands (the out-of-line copy is 0x00414C90); Reset stays the out-of-line ?Reset@?$CCountedPointer@VCConsole@@@@QAEXPAVCConsole@@@Z
// 0x00413520 (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL: declaration only).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CTBaseSingleton.h"

#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#include "engine/CInputProcessConsole.h"

void CInputProcessConsole::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    if (CTBaseSingleton<CConsole>::Get().ProcessInput(event))
        processed.SetAsPerformedEvent();
}