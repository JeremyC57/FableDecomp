// CDefPointer::Reset(T*) -- adopt a raw pointer: release the current def (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CDefPointer@$$CBVCPhysicsDef@@@@QAEXPBVCPhysicsDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B0F70, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CPhysicsDef>::Reset(const CPhysicsDef*) that the tc_physics_base TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_physics_base.obj module stream lists ?Reset@?$CDefPointer@$$CBVCPhysicsDef@@@@QAEXPBVCPhysicsDef@@@Z.
// Placement: the module lists one Reset(const T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the adopting body
// is the per-row opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT of engine/CDefPointer.h (coordinator ruling 4, 2026-12-17).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#include "engine/CDefPointer.h"
#include "engine/CPhysicsDef.h"

template void CDefPointer<const CPhysicsDef>::Reset(const CPhysicsDef*);
