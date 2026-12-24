// CThingAICreatureInit::~CThingAICreatureInit() -- the compiler-generated destructor: destroys the overriding brain name, then the script name
// Leaf: ??1CThingAICreatureInit@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAD50; no vftable store.
// Name: directly after the constructor 0x004FACD0; CTCCreatureGenerator::CreateCreaturesUndead 0x0074AF50 calls it under this name.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThingAICreatureInit.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CThingAICreatureInit TDestroyed;
void EmitDestructor_004fad50(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
