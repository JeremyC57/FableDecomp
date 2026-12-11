// CWideScreenMagicPauseEntities::~CWideScreenMagicPauseEntities()
// Leaf: ??1CWideScreenMagicPauseEntities@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBE0B3, oracle length 13 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov ecx,[ecx] ; mov eax,[ecx] ; push 0 ; call [eax+5ECh] ; ret
// The scope object holds one pointer (+0x00) and on destruction calls virtual slot 379 (+0x5EC) of
// it with false: un-pausing the entities it paused on construction. No vtable of its own.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CWideScreenMagicPauseEntities::~CWideScreenMagicPauseEntities
//   strongly out of line over a local model (a 380-slot stand-in interface with `SetPaused` at slot 379), so the includers that emit the
//   shared header body as a pick-any COMDAT (Codex pass 32 row 0x00D67890; landed 0x00CBE09A) gave LNK2005 in the /FORCE link. The row now
//   includes engine/CWideScreenMagicPauseEntities.h (the in-class dtor: `Game->PauseAllNonScriptedEntities(false)`, slot 379 +0x5EC of
//   CGameScriptInterfaceBase) with the header set of the landed ctor row 0x00CBE09A, and makes this object emit the dtor out of line through
//   an anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x00C56E60).
//   Was: `struct CWideScreenMagicPauseEntities { ITarget* Target; ~CWideScreenMagicPauseEntities(); }` over a local 380-slot interface.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CWideScreenMagicPauseEntities::~CWideScreenMagicPauseEntities out of
// line as a pick-any COMDAT (retail 0x00CBE0B3 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCWideScreenMagicPauseEntitiesDestructor(CWideScreenMagicPauseEntities* pause)
{
    pause->CWideScreenMagicPauseEntities::~CWideScreenMagicPauseEntities();
}
#pragma inline_depth()
}
