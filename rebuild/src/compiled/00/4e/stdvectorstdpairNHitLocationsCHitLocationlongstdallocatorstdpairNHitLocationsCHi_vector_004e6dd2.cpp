// std::vector<std::pair<NHitLocations::CHitLocation, long> >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@U?$pair@VCHitLocation@NHitLocations@@J@std@@V?$allocator@U?$pair@VCHitLocation@NHitLocations@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E6DD2, 35 bytes, thiscall; size TU
// Identity: its only caller is ~CTCHitLocations 0x004E7E7F, which binds this spelling; FableWin.pdb has it.
// Callees: __destroy_aux<pair<NHitLocations::CHitLocation, long>*> 0x004E1C5C, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NHitLocations_CHitLocation.h"
#pragma optimize("s", on)
template std::vector<std::pair<NHitLocations::CHitLocation, long> >::~vector();
