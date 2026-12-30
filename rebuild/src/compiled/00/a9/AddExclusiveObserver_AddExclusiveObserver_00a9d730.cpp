// public: void __thiscall C3DAnimationManager::Initialise(CMeshDataBank *)
// Leaf: ?Initialise@C3DAnimationManager@@QAEXPAVCMeshDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D730.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CMeshDataBank;
#define FABLE_RETAIL_C3DANIMATIONMANAGER_INITIALISE_ONE
#include "engine/C3DAnimationManager.h"
// Leaf: ?M@C3DAnimationManager@@QAEXK@Z
void C3DAnimationManager::Initialise(CMeshDataBank* mesh_bank)
{
    MeshBank = mesh_bank;
}
