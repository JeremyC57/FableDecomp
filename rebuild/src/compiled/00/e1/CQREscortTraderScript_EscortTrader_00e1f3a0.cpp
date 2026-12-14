// CQR_EscortTraderScript::EscortTrader() -- pump the game interface until the trader has departed or the script thread is being terminated
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1F3A0, length 52 bytes.
// Callees: CScriptBase::IsActiveThreadTerminating @ 0x00CB7940 (landed; reads the active thread at
// +0x2c), game-interface vtable slot 7 (+0x1c, Pump) through the interface pointer at +0x40.
// Layout: the retail script base is 0x48 bytes (CScriptBase 0x40 + the quest base's interface
// pointer at +0x40 and one more word); the PDB members of CQR_EscortTraderScript sit 0x14 higher in
// Ego_r.pdb (debug-build containers), so PDB TraderDeparted (+0x65) is retail +0x51.
// Shape: `while (!TraderDeparted) { Pump(); if (terminating) return; }` then a final
// IsActiveThreadTerminating() whose discarded result VC7.1 turns into a tail `jmp`; the loop is
// rotated (entry test + bottom test) with the 6-byte `lea ebx,[ebx]` alignment pad.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF502 scope route: CQR_EscortTraderScript lives in NScript (the PDB spelling's scope)
//   Naming (NF502 scope route, R499-5): CQR_EscortTraderScript moved into NScript from the PDB spelling (was ?EscortTrader@CQR_EscortTraderScript@@QAEXXZ); body unchanged
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e1f3a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?EscortTrader@CQR_EscortTraderScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"

void NScript::CQR_EscortTraderScript::EscortTrader()
{
    while (!TraderDeparted) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    IsActiveThreadTerminating();
}
