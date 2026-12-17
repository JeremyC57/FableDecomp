// CDefPointer::Reset(T*) -- adopt a raw pointer: release the current def (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CDefPointer@$$CBVCSpotLightDef@@@@QAEXPBVCSpotLightDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00732550, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CSpotLightDef>::Reset(const CSpotLightDef*) that the tc_spot_light TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_spot_light.obj module stream lists ?Reset@?$CDefPointer@$$CBVCSpotLightDef@@@@QAEXPBVCSpotLightDef@@@Z.
// Placement: the module lists one Reset(const T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the adopting body
// is the per-row opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT of engine/CDefPointer.h (coordinator ruling 4, 2026-12-17).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CSPOTLIGHTDEF
#include "engine/CDefPointer.h"
#include "engine/CSpotLightDef.h"

template void CDefPointer<const CSpotLightDef>::Reset(const CSpotLightDef*);
