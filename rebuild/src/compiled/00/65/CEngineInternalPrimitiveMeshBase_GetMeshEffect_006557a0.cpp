#pragma optimize("s",on)
// CDefPointer::SetDynamicCast<U> (release build) -- take the other handle's def: if it differs, release the held def (count down,
// self-delete at zero, empty), re-read the source, store it and AddRef it
// Leaf: ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCDoorDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006557A0, 47 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CDoorDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&)
// that the player_gui_draw_modules TU emits in size mode (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\player_gui_draw_modules.obj module stream lists ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCDoorDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z.
// Placement: the module lists one SetDynamicCast name and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Assign@CIVCP@@QAEXPBU1@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the release-build
// body re-reads the source after the Release call (engine/CDefPointer.h FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD, GOTCHAS).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "engine/CDefPointer.h"

class CDefClassBase;
class CDoorDef;

template void CDefPointer<const CDoorDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&);
