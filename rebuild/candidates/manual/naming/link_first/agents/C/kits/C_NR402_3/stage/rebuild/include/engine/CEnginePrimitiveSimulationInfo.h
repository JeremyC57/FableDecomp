#ifndef FABLE_ENGINE_CENGINEPRIMITIVESIMULATIONINFO_H
#define FABLE_ENGINE_CENGINEPRIMITIVESIMULATIONINFO_H
// CEnginePrimitiveSimulationInfo (egod e03, row 0x00B81820): Ego_r.pdb layout (struct_layouts_egor.tsv: two words, then
// Simulations CArray<CCountedPointer<CEngineSimulationBase> > at +8; held through CIVCountedPointer, so the two words are the
// CIVCountedPointeeBase vptr / IVRefCount; scalar deleting destructor in Ego_d) and ?RunSimulation@CEnginePrimitiveSimulationInfo@@QAEXXZ
// (Ego_r / FableWin; retail out-of-line copy 0x00B80B40, expanded by CEngineSimulationManager::FrameStart; its body is the row's,
// Ego_d locals itr / sim). Declarations only.
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
#include "engine/CEngineSimulationBase.h"
class CEnginePrimitiveSimulationInfo : public CIVCountedPointeeBase {
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
    // Opt-in (row 0x00B81E00): ??0CEnginePrimitiveSimulationInfo@@QAE@XZ (Ego_r.pdb, FableWin.pdb). The destructor is compiler-made in both PDBs.
    CEnginePrimitiveSimulationInfo();                                    // 0x00B81E00
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION
    // Opt-in (rows 0x00B82330, 0x00B9DE90, 0x00BCFCB0, 0x00BCFDE0): ?AddSimulation@CEnginePrimitiveSimulationInfo@@QAEXKABV?$CCountedPointer@VCEngineSimulationBase@@@@@Z
    // (Ego_r.pdb). Declaration only.
    void AddSimulation(unsigned long index, const CCountedPointer<CEngineSimulationBase>& simulation);   // 0x00B82330
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_FINDSIMULATION
    // Opt-in (kit C_NHEAD_3, row 0x00BD7110): ?FindSimulation@CEnginePrimitiveSimulationInfo@@QAEPAVCEngineSimulationBase@@K@Z (both PDBs). Declaration only.
    CEngineSimulationBase* FindSimulation(unsigned long index);          // 0x00B812C0
#endif
    void RunSimulation();                                                // 0x00B80B40
    void Clear();                                                        // 0x00B81E20
    CArray<CCountedPointer<CEngineSimulationBase> > Simulations;         // +0x08
};
#endif
