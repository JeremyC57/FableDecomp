// CMeshDataBank::ProcessLoadingQueue(use_time_limit, end_time) -- the loading queues of the meshes, the physics meshes and the animations
// Leaf: ?ProcessLoadingQueue@CMeshDataBank@@QAEX_NN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A23B00, 80 bytes, `ret 0Ch`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CResourceBank::ProcessLoadingQueue 0x009FC410.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANK_PROCESSLOADINGQUEUE
#include "fable_string.h"
#include "engine/CMeshDataBank.h"

void CMeshDataBank::ProcessLoadingQueue(bool use_time_limit, double end_time)
{
    MeshResourceBank.ProcessLoadingQueue(use_time_limit, end_time);
    PhysicsMeshResourceBank.ProcessLoadingQueue(use_time_limit, end_time);
    AnimationResourceBank.ProcessLoadingQueue(use_time_limit, end_time);
}
