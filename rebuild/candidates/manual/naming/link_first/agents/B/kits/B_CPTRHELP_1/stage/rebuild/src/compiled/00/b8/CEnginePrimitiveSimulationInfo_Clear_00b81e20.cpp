// CEnginePrimitiveSimulationInfo::Clear() -- empties the Simulations array: STLport 4.6 vector::clear() = erase(begin(), end())
//   (copy the empty tail onto the first element, destroy every old element, rewrite the finish pointer; no empty-range test).
// Leaf: ?Clear@CEnginePrimitiveSimulationInfo@@QAEXXZ
// Naming wave 28 (family c697): ?Clear@CEnginePrimitiveSimulationInfo@@QAEXXZ (Ego_r.pdb 0x00A29FB0 / FableWin.pdb 0x02D7CC40; Ego_r donor
//   order ctor -> Clear = retail ctor 0x00B81E00 -> 0x00B81E20; the landed caller ~CEngineInternalPrimitiveMeshBase 0x00BEBC50 binds it).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81E20, 50 bytes. RELOCATION_MATCH.
// Port (account B link-first, B_CPTRHELP_1): the row-local CSimulationPointer / tag model and its Move_00b82ec0 / DestroyRange_00b83580
//   stand-in callees replaced by engine/CEnginePrimitiveSimulationInfo.h (Simulations: CArray<CCountedPointer<CEngineSimulationBase> > +0x08,
//   Ego_r.pdb) + stlport/fable_containers.h. The callees are now the STLport instances the vector's other members bind:
//   std::__copy<CCountedPointer<CEngineSimulationBase>*, ..., int> 0x00B82EC0 (as resize 0x00B840C0) and
//   std::__destroy_aux<CCountedPointer<CEngineSimulationBase>*> 0x00B83580 (as _M_insert_overflow 0x00B83C30, ~vector 0x00B83DF0), both
//   __fastcall (the destroy through the header's existing FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL opt-in). Every shared COMDAT comdat_cmp
//   IDENTICAL to 0x00B840C0 (5), 0x00B83C30 (6), 0x00B83DF0 (4) and to the 0x00B82EC0 / 0x00B83580 selves (4 / 4).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveSimulationInfo.h"
#include "stlport/fable_containers.h"

void CEnginePrimitiveSimulationInfo::Clear()
{
    Simulations.clear();
}
