// CInstanceManager's scalar deleting destructor, called by ~CSoundPlayer 0x00C16130: the destructor 0x00C2D3B0, then operator delete

// Leaf: ??_GCInstanceManager@@QAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#include "libpk/CInstanceManager.h"
namespace {   // Fidelity: scaffolding, not retail
void DeleteCInstanceManager(CInstanceManager* object)
{
    delete object;
}
}
