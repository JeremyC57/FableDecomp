// CEngineSimulationBase::GetMaximumDistanceError() -- the simulation manager's maximum distance error, shared by every simulation
// Leaf: ?GetMaximumDistanceError@CEngineSimulationBase@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B806D0, 9 bytes, float in st0. Slot 5 of the CEngineSimulationBase vtable
//   0x012A38FC (four more derived vtables reference it); Ego_r.pdb `?GetMaximumDistanceError@CEngineSimulationBase@@UBEMXZ`
//   (public virtual const) forwarding to the inline `?GetMaximumDistanceError@CEngineSimulationManager@@QBEMXZ`.
// Data: NEngineInternal::GPSimulationManager 0x01436E68 (Ego_d.pdb); MaxDistanceError +0x24 through the manager's inline GetMaximumDistanceError
//   (engine/CEngineSimulationManager.h, FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM).
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM
#include "engine/CEngineSimulationBase.h"
#include "engine/CEngineSimulationManager.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

float CEngineSimulationBase::GetMaximumDistanceError() const
{
    return NEngineInternal::GPSimulationManager->GetMaximumDistanceError();
}
