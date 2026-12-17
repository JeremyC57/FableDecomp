#pragma optimize("s", on)
// CDefPointer::SetDynamicCast<U> (release build) -- take the other handle's def: if it differs, release the held def (count down,
// self-delete at zero, empty), re-read the source, store it and AddRef it
// Leaf: ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCInventoryCategoryDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C09F6, 47 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CInventoryCategoryDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&)
// that the tc_inventory_base TU emits in size mode (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_inventory_base.obj module stream lists ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCInventoryCategoryDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 2 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the release-build
// body re-reads the source after the Release call (engine/CDefPointer.h FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD, GOTCHAS).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "engine/CDefPointer.h"

class CDefClassBase;
class CInventoryCategoryDef;

template void CDefPointer<const CInventoryCategoryDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&);
