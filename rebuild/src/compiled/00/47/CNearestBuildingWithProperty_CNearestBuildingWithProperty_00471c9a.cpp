// COpinionTransientOffset::COpinionTransientOffset(const COpinionTransientOffset& other) -- copy the six words in member order
// Leaf: ??0COpinionTransientOffset@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471C9A, 43 bytes. No callees.
// Identity: called by 0x00471C79 (std::list<COpinionTransientOffset>::_M_create_node); Ego_r.pdb names the user copy constructor. Was under the propagated name CNearestBuildingWithProperty.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset

#include <new>
#include "rebuild_abi.h"
namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 emit the class's inline copy constructor (this row) out of line
void CopyOne(void* to, const COpinionTransientOffset& from) { new (to) COpinionTransientOffset(from); }
}
