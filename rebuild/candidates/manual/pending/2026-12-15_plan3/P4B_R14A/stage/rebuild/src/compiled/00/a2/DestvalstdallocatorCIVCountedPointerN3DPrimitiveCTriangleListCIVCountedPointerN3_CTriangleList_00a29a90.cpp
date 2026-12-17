// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VC3DMeshLODInfo@@@@QAEXPAVC3DMeshLODInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29A90, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<C3DMeshLODInfo>::Reset(C3DMeshLODInfo*) that the lib_mesh_data_bank TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_mesh_data_bank.obj module stream lists ?Reset@?$CIVCountedPointer@VC3DMeshLODInfo@@@@QAEXPAVC3DMeshLODInfo@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 5 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANKENTRY_LODINFO_FRIEND
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_MESHGENERATORS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_MESH_STATS_PASS33
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/C3DMeshLODInfo.h"

template void CIVCountedPointer<C3DMeshLODInfo>::Reset(C3DMeshLODInfo*);
