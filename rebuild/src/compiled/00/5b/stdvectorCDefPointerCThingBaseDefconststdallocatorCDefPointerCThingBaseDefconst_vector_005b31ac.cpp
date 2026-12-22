// std::vector<CDefPointer<const CThingBaseDef> >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B31AC, 35 bytes, thiscall; size TU
// Identity: both calls are in 0x005AD305 at the end of the function, on two local vectors; the callee is the range destructor of CDefPointer<const CThingBaseDef>. Twin: the landed _M_clear 0x005B31EC. FableWin.pdb has the spelling (one PDB).
// Callees: __destroy_aux<CDefPointer<const CThingBaseDef>*> 0x005B26E9, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
#pragma optimize("s", on)
template std::vector<CDefPointer<const CThingBaseDef> >::~vector();
