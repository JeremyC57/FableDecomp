// CSymbolMap::CSymbolInfo::~CSymbolInfo() -- the compiler-generated destructor: destroys the entry name, then the group name
// Leaf: ??1CSymbolInfo@CSymbolMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F8FC0; no vftable store.
// Name: same unit as ~pair<CCharString,CSymbolInfo> 0x006FB460 and its std::_Destroy 0x006FB8D0.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CSymbolMap::CSymbolInfo TDestroyed;
void EmitDestructor_006f8fc0(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
