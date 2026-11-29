// CTimer::CTimer() -- a script timer: its index is a new timer allocated by the thing manager
// Leaf: ??0CTimer@@QAE@XZ
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD4450, length 23 bytes (+ int3 padding). 67 callers.
// Callees: the thing manager global @ 0x0143E8F8, vtable slot 87 (+0x15c, long: a new timer index; the
// same slot as the landed CCrateTeamManager constructor 0x00CDB360). The sibling 0x00CD4470 frees it
// through slot 88.
// PDB CTimer = { long TimerIndex } (4 bytes).
// Shape: `this` kept in esi across the virtual call, the index stored from eax, `this` returned.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00CD4450): the body is the shared inline CTimer() of engine/CTimer.h (opt-in
//   FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER: `TimerIndex(pDSTGame->RegisterTimer())`, interface slot 87, the opt-in the Codex
//   pass 31 bandit rows compile it under, EQ to this address), so this object emits it as a pick-any COMDAT, not a strong copy (the local
//   87-slot interface model is replaced by engine/CGameScriptInterfaceBase.h).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x004371A0 / 0x0041C780 form): a placement construction through the
//   header's inline constructor with inline expansion switched off for this one helper, so this object emits the constructor out of line
//   as a pick-any COMDAT. Internal to this TU (hashed name); never called.
#pragma inline_depth(0)
void ReferenceTimerCtor(void* where)
{
    new (where) CTimer;
}
#pragma inline_depth()
}
