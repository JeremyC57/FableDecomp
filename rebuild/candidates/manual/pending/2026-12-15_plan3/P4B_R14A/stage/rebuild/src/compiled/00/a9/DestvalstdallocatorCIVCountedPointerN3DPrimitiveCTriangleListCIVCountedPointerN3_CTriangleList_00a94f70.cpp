// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@@QAEXPAVCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A94F70, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<N3DPrimitive::CAnimatedBlock::CDeviceIndependent>::Reset(N3DPrimitive::CAnimatedBlock::CDeviceIndependent*) that the lib_3d_primitive_2 TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_3d_primitive_2.obj module stream lists ?Reset@?$CIVCountedPointer@VCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@@QAEXPAVCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@Z.
// Placement: the module lists one Reset(T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_CANIMATEDBLOCK_DATA
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DPrimitive2.h"

template void CIVCountedPointer<N3DPrimitive::CAnimatedBlock::CDeviceIndependent>::Reset(N3DPrimitive::CAnimatedBlock::CDeviceIndependent*);
