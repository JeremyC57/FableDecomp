// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCAnimationData@C3DAnimationInfo@@@@QAEXPAVCAnimationData@C3DAnimationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29CE0, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<C3DAnimationInfo::CAnimationData>::Reset(C3DAnimationInfo::CAnimationData*) that the lib_mesh_data_bank TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_mesh_data_bank.obj module stream lists ?Reset@?$CIVCountedPointer@VCAnimationData@C3DAnimationInfo@@@@QAEXPAVCAnimationData@C3DAnimationInfo@@@Z.
// Placement (proven, coordinator ruling 2026-12-17 item 2): pinned between the agree_pdb CCountedPointer anchors 0x00A29C50
// Reset<C3DAnimation2> and 0x00A29D20 Reset<CMeshDataBankEntry>, the gap the module listing gives CAnimationData; one candidate.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimation2.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/GFSizeof.h"

template void CIVCountedPointer<C3DAnimationInfo::CAnimationData>::Reset(C3DAnimationInfo::CAnimationData*);
