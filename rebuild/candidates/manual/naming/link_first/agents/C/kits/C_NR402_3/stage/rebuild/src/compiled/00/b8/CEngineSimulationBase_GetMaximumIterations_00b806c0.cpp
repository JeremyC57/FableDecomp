// CEngineSimulationBase::GetMaximumIterations() const -- the simulation manager's maximum iteration count, shared by every simulation
// Leaf: ?GetMaximumIterations@CEngineSimulationBase@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B806C0, 9 bytes: `mov eax,[0x01436E68] ; mov eax,[eax+20h] ; ret` (thiscall, `this` unused).
//   Slot 4 of the CEngineSimulationBase vftable 0x012A38FC (RTTI .?AVCEngineSimulationBase@@; also slot 4 of the four derived cloth
//   vftables 0x012A3924 / 0x012A3998 / 0x012A39C0 / 0x012A39EC, inherited: ghidra_out/rtti_bases.tsv), next to GetMaximumDistanceError
//   (slot 5, 0x00B806D0, agree_pdb, +0x24 of the same global).
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CEngineSimulationBase.h (public virtual const, slot 4), Ego_r.pdb
//   0x00A28AB0 / FableWin.pdb ?GetMaximumIterations@CEngineSimulationBase@@UBEJXZ. Second check (NF542-2): Ego_r's 9-byte twin is the same
//   shape (global manager pointer, one member load, `ret`); FableWin's calls ?GetMaximumIterations@CEngineSimulationManager@@QBEKXZ, which
//   retail and Ego_r expand. Slot neighbours: slot 3 is ret 4 (GetDeltaTransform, agree_pdb) in the derived vftables and slot 5 ret 0
//   (agree_pdb). Was the row-local ?GetMaximumIterations@CEngineSimulationBase@@QAEPAXXZ.
// Data: NEngineInternal::GPSimulationManager 0x01436E68 (Ego_d.pdb); MaxIterations +0x20 through the manager's inline GetMaximumIterations
//   (engine/CEngineSimulationManager.h, FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM).
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM
#include "engine/CEngineSimulationBase.h"
#include "engine/CEngineSimulationManager.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

long CEngineSimulationBase::GetMaximumIterations() const
{
    return NEngineInternal::GPSimulationManager->GetMaximumIterations();
}
