// std::pair<CCharString, CScriptInfo>::~pair() -- the compiler-generated destructor: destroys the script name in the info, then the key
// Leaf: ??1?$pair@VCCharString@@VCScriptInfo@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB6000; no vftable store.
// Name: between the copy constructor 0x00CB5F50 and the constructor 0x00CB6020 of the same pair.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CScriptInfo.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef std::pair<CCharString, CScriptInfo> TDestroyed;
void EmitDestructor_00cb6000(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
