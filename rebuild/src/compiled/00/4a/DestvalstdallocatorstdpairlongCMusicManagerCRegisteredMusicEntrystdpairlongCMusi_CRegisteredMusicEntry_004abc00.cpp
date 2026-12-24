// std::_Destroy<CAtmosCopyInfo>(CAtmosCopyInfo*) -- destroy a CAtmosCopyInfo in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@VCAtmosCopyInfo@@@std@@YIXPAVCAtmosCopyInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ABC00; no vftable store.
// Name: third of the chain ~T 0x004A8FB0, ??_G 0x004AA690, std::_Destroy 0x004ABC00.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CAtmosCopyInfo.h"

template void __fastcall std::_Destroy<CAtmosCopyInfo >(CAtmosCopyInfo*);
