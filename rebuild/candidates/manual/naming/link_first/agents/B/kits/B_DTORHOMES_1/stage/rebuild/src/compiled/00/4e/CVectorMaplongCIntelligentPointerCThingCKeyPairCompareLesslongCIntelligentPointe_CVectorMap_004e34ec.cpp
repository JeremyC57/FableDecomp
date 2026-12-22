// std::vector<std::pair<long, CIntelligentPointer<CThing> > >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$allocator@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E34EC, 35 bytes, thiscall; size TU
// Identity: the vector inside CVectorMap<long, CIntelligentPointer<CThing> > (Ego_r.pdb CTCBoastingPodium::BoastingPositions, ~CTCBoastingPodium 0x004E7578); the callee is the range destructor of that pair.
//   The 5-byte jumps 0x004E407D and 0x004E4D7E are the wrapping destructors (~CVectorMap). FableWin.pdb has the spelling.
// Callees: __destroy_aux<pair<long, CIntelligentPointer<CThing> >*> 0x004DD79F, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::vector<std::pair<long, CIntelligentPointer<CThing> > >::~vector();
