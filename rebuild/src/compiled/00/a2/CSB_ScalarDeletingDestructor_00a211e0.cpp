// CSBIAgents::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCSBIAgents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A211E0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129CC94, RTTI .?AVCSBIAgents@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb.
//   RTTI bases: .?AVCSBInput@@, .?AVCSB@@.
// Shape: only CSB has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0129CC1C; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCSB@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; it is never called.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#define FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
#define FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
#include "engine/CSBIAgents.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CSBIAgents& other)
{
    return new CSBIAgents(other);
}
}
