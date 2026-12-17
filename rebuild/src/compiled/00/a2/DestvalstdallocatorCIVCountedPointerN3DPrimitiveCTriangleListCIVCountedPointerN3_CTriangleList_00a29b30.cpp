// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCPhysicsMesh@@@@QAEXPAVCPhysicsMesh@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29B30, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<CPhysicsMesh>::Reset(CPhysicsMesh*) that the lib_mesh_data_bank TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_mesh_data_bank.obj module stream lists ?Reset@?$CIVCountedPointer@VCPhysicsMesh@@@@QAEXPAVCPhysicsMesh@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 3 of 5 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CPhysicsMesh.h"

template void CIVCountedPointer<CPhysicsMesh>::Reset(CPhysicsMesh*);
