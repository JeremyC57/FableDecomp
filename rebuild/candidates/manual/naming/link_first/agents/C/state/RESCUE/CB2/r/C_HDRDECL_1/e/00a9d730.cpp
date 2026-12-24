// C3DAnimationManager::Initialise(CMeshDataBank* mesh_bank) -- keeps the mesh bank
// Leaf: ?Initialise@C3DAnimationManager@@QAEXPAVCMeshDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D730.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DANIMATIONMANAGER_INITIALISE
#include "engine/C3DAnimationManager.h"

void C3DAnimationManager::Initialise(CMeshDataBank* mesh_bank)
{
    MeshBank = mesh_bank;
}
