// C3DMeshInfo::CMeshData::~CMeshData() -- release MeshStats, then the four LODMeshes in reverse order; the base stores its table
// Leaf: ??1CMeshData@C3DMeshInfo@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2B6F0.
// Identity: the deleting destructor 0x00A2B6D0 in slot 0 of the RTTI class table 0x0129CDD0 (C3DMeshInfo::CMeshData) calls it; compiler-generated (Ego_r.pdb members LODMeshes +0x08, MeshStats +0x18).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"

namespace {   // Fidelity: scaffolding, not retail: the instance makes VC7.1 emit the class table with the compiler-generated destructors; never called
template <class Data> struct Emit { static void One(Data* data) { new Data; data->Data::~Data(); } };
}
template struct Emit<C3DMeshInfo::CMeshData>;
