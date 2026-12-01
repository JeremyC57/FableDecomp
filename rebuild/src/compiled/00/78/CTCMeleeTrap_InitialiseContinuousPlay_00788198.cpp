// CTCMeleeTrap::InitialiseContinuousPlay() -- start the trap's looping "TRAP_CONTINUOUS" animation (InitialiseAnimation(STrapCycle, true)) and set PlayingContinuous
// Leaf: ?InitialiseContinuousPlay@CTCMeleeTrap@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00788198, thiscall, plain `ret`. Ego_r.pdb 0x0078F73A / FableWin.pdb
//   ?InitialiseContinuousPlay@CTCMeleeTrap@@AAEXXZ (private; both sets, right after InitialiseAnimation).
// Callee: CTCMeleeTrap::InitialiseAnimation(const CCharString&, bool) @ 0x0078809B (was the free stdcall stub _FableCam_788198@8).
// Global: the anonymous-namespace CCharString STrapCycle @ 0x013BAE00 ("TRAP_CONTINUOUS"; Ego_r.pdb / FableWin.pdb
//   `anonymous namespace'::`dynamic initializer for 'STrapCycle'`), pushed by address at 0x0078819C (was a typed-in number).
// Layout: engine/CTCMeleeTrap.h PlayingContinuous +0x60 (was a row-local `CEngine3 { char pad[0x60]; char m_flag; }`).
// Option S unit (owner ruling 2026-11-24; F-WB1-MELEETRAP, 2026-12-01): this file is the OWNER of the unit 0x00788198 + 0x0121F074.
//   STrapCycle is file-local to the trap TU, so its one reader and its definition are one translation unit: the datum is defined
//   here, and its compiler-generated dynamic initializer `_$E1` (0x0121F074, `.text$yc`, reached from the .CRT$XCU entry 0x013745F0;
//   it registers the atexit destructor 0x01229BA8) is the thin row 01/21/global_ESTrapCycle_0121f074.cpp, which only includes this
//   file. Edit this file, never the thin row. Initializer identity (proven): Ego_r.pdb 0x0101196D..0x010119C4 and FableWin.pdb
//   03FF46FB..03FF4776 run, in one TU after REACTION_MANAGER_DEF_INSTANTIATION_NAME, the anonymous-namespace initializers
//   STrapUntriggeredAnimName, STrapTrigger, STrapReset, STrapCycle; retail runs 0x0121F01D "TRAP_UNTRIGGERED" -> 0x0121F03A
//   "TRAP_TRIGGER" -> 0x0121F057 "TRAP_RESET" -> 0x0121F074 "TRAP_CONTINUOUS" (0x1D apart).
// Initializer callees: CCharString::CCharString(const char*, long) 0x0099EBF0, _atexit 0x004012BC, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_INITIALISECONTINUOUSPLAY
#include "fable_string.h"      // CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMeleeTrap.h"

namespace {
CCharString STrapCycle("TRAP_CONTINUOUS", -1);                 // 0x013BAE00
}

void CTCMeleeTrap::InitialiseContinuousPlay()
{
    InitialiseAnimation(STrapCycle, true);
    PlayingContinuous = true;
}
