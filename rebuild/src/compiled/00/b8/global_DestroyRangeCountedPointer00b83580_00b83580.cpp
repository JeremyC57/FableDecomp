// std::__destroy_aux<CCountedPointer<CEngineSimulationBase>*> -- STLport 4.6 _Destroy over [first, last), each CCountedPointer destructor inlined (release the count block, null both words).
// Leaf: ??$__destroy_aux@PAV?$CCountedPointer@VCEngineSimulationBase@@@@@std@@YIXPAV?$CCountedPointer@VCEngineSimulationBase@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B83580, 76 bytes, __fastcall (first ecx, last edx), ret 4. RELOCATION_MATCH; __fastcall through the header's existing FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL opt-in (no per-row flag). Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its callers vector<CCountedPointer<CEngineSimulationBase> >::_M_insert_overflow 0x00B83C30, ~vector 0x00B83DF0 and resize
//   0x00B840C0 bind it (reloc_bindings); 4 / 4 shared COMDATs IDENTICAL to 0x00B83C30 and to 0x00B83DF0 (0x00B840C0 emits no copy).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSimulationBase;

template void FABLE_FASTCALL std::__destroy_aux<CCountedPointer<CEngineSimulationBase> *>(CCountedPointer<CEngineSimulationBase> *, CCountedPointer<CEngineSimulationBase> *, std::__false_type const &);
