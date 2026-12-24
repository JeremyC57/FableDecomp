// CAtmosCopyInfo::~CAtmosCopyInfo() -- the compiler-generated destructor: destroys the HD file name, then the DVD file name
// Leaf: ??1CAtmosCopyInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A8FB0; no vftable store.
// Name: first of the chain ~T 0x004A8FB0, ??_G 0x004AA690, std::_Destroy 0x004ABC00 of list<CAtmosCopyInfo> CWorld::AtmosBanksWaitingToCopy.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CAtmosCopyInfo.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CAtmosCopyInfo TDestroyed;
void EmitDestructor_004a8fb0(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
