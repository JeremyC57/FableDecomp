// CMainGameComponentInit::~CMainGameComponentInit() -- destroy the save, quest, holy-site and world names in reverse member order
// Leaf: ??1CMainGameComponentInit@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004131D0, 35 bytes. Callees: ~CWideString 0x0099B510, ~CCharString 0x0099EAE0.
// Naming: Ego_r.pdb / FableWin.pdb ??1CMainGameComponentInit@@QAE@XZ at 0x004131D0 (engine/CMainGameComponentInit.h names it out of
// line in both PDBs); the catalog name std::_Dest_val<std::allocator<CMacro>,CMacro> was propagated, and the row was the stand-in
// free function ?Dest_val@@YIXPAUCStringRecord_004131d0@@@Z on a row-local four-string record.
//
// Body: the reverse-order destruction of the 16-byte class's four one-word string members:
//   +0xc SaveGameName (~CWideString @ 0x0099B510), +0x8 InitialQuestName (~CCharString @ 0x0099EAE0),
//   +0x4 InitialWorldHolySiteName, then +0x0 InitialWorldName as the tail jump (mov ecx,esi ; pop esi ; jmp 0x0099B510).
#include "engine/CMainGameComponentInit.h"

inline CMainGameComponentInit::~CMainGameComponentInit()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CMainGameComponentInit& object) { object.CMainGameComponentInit::~CMainGameComponentInit(); }
#pragma inline_depth()
}
