// std::vector<CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator>::erase(first, last) -- move the tail down and return first
// Leaf: ?erase@?$vector@VCPrimitiveIterator@CEngineInternalPrimitiveParticleGroup@@V?$allocator@VCPrimitiveIterator@CEngineInternalPrimitiveParticleGroup@@@std@@@std@@QAEPAVCPrimitiveIterator@CEngineInternalPrimitiveParticleGroup@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBD7B0, 59 bytes, thiscall `ret 8`.
// Identity: the landed resize 0x00BBDD40 of the same vector calls it with this spelling; CEngineInternalPrimitiveParticleGroup::ClearAllChildPrimitives
//   0x00BBD200 (PDB name) erases PrimitiveIDToIterator (Ego_r.pdb: CArray<CPrimitiveIterator>, 8-byte elements) with it.
// Callees: none.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineInternalPrimitiveParticleGroup.h"
typedef CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator TPrimitiveIterator;
template TPrimitiveIterator* std::vector<TPrimitiveIterator>::erase(TPrimitiveIterator*, TPrimitiveIterator*);
