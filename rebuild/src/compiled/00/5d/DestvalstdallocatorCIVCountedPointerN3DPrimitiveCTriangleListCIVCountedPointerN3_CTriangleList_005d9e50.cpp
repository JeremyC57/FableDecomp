// CDefPointer::Reset(T*) -- adopt a raw pointer: release the current def (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CDefPointer@$$CBVCThingBaseDef@@@@QAEXPBVCThingBaseDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9E50, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CThingBaseDef>::Reset(const CThingBaseDef*) that the tc_inventory_item TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_inventory_item.obj module stream lists ?Reset@?$CDefPointer@$$CBVCThingBaseDef@@@@QAEXPBVCThingBaseDef@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 2 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the adopting body
// is the per-row opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT of engine/CDefPointer.h (coordinator ruling 4, 2026-12-17).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"

template void CDefPointer<const CThingBaseDef>::Reset(const CThingBaseDef*);
