// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCManagedTextureData@@@@QAEXPAVCManagedTextureData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6AF40, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<CManagedTextureData>::Reset(CManagedTextureData*) that the lib_texture_manager_2 TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_texture_manager_2.obj module stream lists ?Reset@?$CIVCountedPointer@VCManagedTextureData@@@@QAEXPAVCManagedTextureData@@@Z.
// Placement: the module lists one Reset(T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CManagedTextureData.h"

template void CIVCountedPointer<CManagedTextureData>::Reset(CManagedTextureData*);
