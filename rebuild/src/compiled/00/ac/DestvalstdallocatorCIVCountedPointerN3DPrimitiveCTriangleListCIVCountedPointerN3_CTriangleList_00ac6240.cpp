// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCMapFilenames@C3DMeshFileEngineMaterialChunk@@@@QAEXPAVCMapFilenames@C3DMeshFileEngineMaterialChunk@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC6240, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<C3DMeshFileEngineMaterialChunk::CMapFilenames>::Reset(C3DMeshFileEngineMaterialChunk::CMapFilenames*) that the lib_3d_mesh_file_engine_material TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_3d_mesh_file_engine_material.obj module stream lists ?Reset@?$CIVCountedPointer@VCMapFilenames@C3DMeshFileEngineMaterialChunk@@@@QAEXPAVCMapFilenames@C3DMeshFileEngineMaterialChunk@@@Z.
// Placement: the module lists one Reset(T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DMeshFileEngineMaterialChunk.h"

template void CIVCountedPointer<C3DMeshFileEngineMaterialChunk::CMapFilenames>::Reset(C3DMeshFileEngineMaterialChunk::CMapFilenames*);
