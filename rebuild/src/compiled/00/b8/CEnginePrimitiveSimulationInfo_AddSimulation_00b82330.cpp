// CEnginePrimitiveSimulationInfo::AddSimulation(unsigned long index, const CCountedPointer<CEngineSimulationBase>& simulation) -- grows the simulation array to cover the index (null-filled) and stores the counted simulation pointer in that slot
// Leaf: ?AddSimulation@CEnginePrimitiveSimulationInfo@@QAEXKABV?$CCountedPointer@VCEngineSimulationBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B82330, length 141 bytes.
// Signature: Ego_r.pdb.
// Callees: std::vector<CCountedPointer<CEngineSimulationBase> >::resize(size_type, const T&) 0x00B840C0, the count block's DeleteFunc (+4, object in ecx) and
//   operator delete 0x00BFE9BC when the count of a replaced pointer drops to zero.
// Classes: all from the shared headers (Simulations +0x08, CArray<CCountedPointer<CEngineSimulationBase> >).
// Shape: the new size is `max(index + 1, size())`, written as the conditional that reads size() again in its arm; resize's fill value is a null
//   CCountedPointer temporary (zeroed after the argument pushes); the assignment is CCountedPointer::operator= of the shared header.
// Switches: the vector bodies are visible, as in Fable.exe: only then does VC7.1 know that resize keeps no reference to the null temporary, and it
//   drops the temporary's destructor. The copies of the vector functions in this object are equal to their homes 0x00B840C0, 0x00B83E70, 0x00B83C30,
//   0x00B83580, 0x00B83020, 0x00B82EC0, 0x00B82E90, 0x00B82E30, 0x00B82DF0 and 0x00B82860.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION
#include "engine/CEnginePrimitiveSimulationInfo.h"

void CEnginePrimitiveSimulationInfo::AddSimulation(unsigned long index, const CCountedPointer<CEngineSimulationBase>& simulation)
{
    Simulations.resize(Simulations.size() > index + 1 ? Simulations.size() : index + 1, CCountedPointer<CEngineSimulationBase>());
    Simulations[index] = simulation;
}
