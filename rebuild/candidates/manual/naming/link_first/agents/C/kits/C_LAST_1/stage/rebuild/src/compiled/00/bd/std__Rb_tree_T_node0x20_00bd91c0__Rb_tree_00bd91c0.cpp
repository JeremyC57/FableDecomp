// CEngineInternalPrimitiveAnimatedMesh::CCache::CCache() -- an empty BoneScalings map
// Leaf: ??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD91C0, 54 bytes; unreferenced in retail (no call, no data).
// Identity: FableWin.pdb names ??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ (one PDB). CCache holds one member, map<unsigned long, CArray<C3DVector> >
//   BoneScalings (Ego_r.pdb), at +0xD4 of the mesh. The body is that map's, a new header node;
//   the pair 0x00BD91C0 / 0x00BD9200 stands after map::operator[] 0x00BD9110 and before ~CEngineInternalPrimitiveAnimatedMesh 0x00BD9250, which
//   expands the same destructor on +0xD4 (0x00BD925C), and the constructor 0x00BD92E0. The map's own pair is 0x00BD9080 / 0x00BD90C0.
// Form: both PDBs flag the constructor as compiler-generated; its empty body is written out in the header behind an opt-in. The array below
//   hands its address to the vector iterator, which makes VC7.1 emit it out of line.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CCACHE_CTOR   // CCache() { }
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SKELETALMORPH
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DBONE2_GETNAMECRC
#define FABLE_RETAIL_C3DMESH2_BONES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00BD8A10
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C3DBone2.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
namespace {   // Emission harness (not a retail function)
void MakeCaches() { CEngineInternalPrimitiveAnimatedMesh::CCache caches[2]; }
}
