// CInstanceManager's scalar deleting destructor, called by ~CSoundPlayer 0x00C16130: the destructor 0x00C2D3B0, then operator delete

// Leaf: ??_GCInstanceManager@@QAEPAXI@Z
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#include "libpk/CInstanceManager.h"
namespace {   // Fidelity: scaffolding, not retail
void DeleteCInstanceManager(CInstanceManager* object)
{
    delete object;
}
}
