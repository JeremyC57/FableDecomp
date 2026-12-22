// std::vector<std::pair<unsigned long, CAnimationEntry> >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461F3B, 35 bytes, thiscall; size TU
// Identity: the vector inside Ego_r.pdb CAnimationSet::Anims (CVectorMap<unsigned long, CAnimationEntry>); the callee is the range destructor of that pair. Destroyed by 0x0046CDFC, 0x0047367A, 0x004EBA84;
//   the 5-byte jumps 0x00463BFA, 0x00464BE4, 0x0046A12B are the wrapping destructors (~CVectorMap, ~CAnimationSet). FableWin.pdb has the spelling (one PDB).
// Callees: __destroy_aux<pair<unsigned long, CAnimationEntry>*> 0x00454404, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)
template std::vector<std::pair<unsigned long, CAnimationEntry> >::~vector();
