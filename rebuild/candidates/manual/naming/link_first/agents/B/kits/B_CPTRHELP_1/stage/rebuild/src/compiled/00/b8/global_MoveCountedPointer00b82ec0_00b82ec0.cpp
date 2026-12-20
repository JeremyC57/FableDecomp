// std::__copy<CCountedPointer<CEngineSimulationBase>*, CCountedPointer<CEngineSimulationBase>*, int> -- STLport 4.6 _algobase.h random-access copy: counted-pointer assignment per element (release the old block, bump the new).
// Leaf: ??$__copy@PAV?$CCountedPointer@VCEngineSimulationBase@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCEngineSimulationBase@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B82EC0, 115 bytes, __fastcall (first ecx, last edx), ret 0Ch. RELOCATION_MATCH. Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its callers vector<CCountedPointer<CEngineSimulationBase> >::resize 0x00B840C0 and (after this kit) CEnginePrimitiveSimulationInfo::Clear
//   0x00B81E20 bind it (reloc_bindings); 4 / 4 shared COMDATs IDENTICAL to the ported 0x00B81E20 object (0x00B840C0 emits no copy).
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSimulationBase;

template CCountedPointer<CEngineSimulationBase> * FABLE_FASTCALL std::__copy<CCountedPointer<CEngineSimulationBase> *, CCountedPointer<CEngineSimulationBase> *, int>(CCountedPointer<CEngineSimulationBase> *, CCountedPointer<CEngineSimulationBase> *, CCountedPointer<CEngineSimulationBase> *, std::random_access_iterator_tag const &, int *);
