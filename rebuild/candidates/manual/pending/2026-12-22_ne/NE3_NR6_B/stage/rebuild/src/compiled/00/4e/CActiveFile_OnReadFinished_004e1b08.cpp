// std::vector<std::pair<CIntelligentPointer<CThing>, long>>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1B08, 35 bytes.
// Identity: called by ~CTCTrapBase 0x007891F8 (HitThings) and ~CTCDExplosion 0x004E3EE1 (Emitters), both of this type in Ego_r.pdb.
// Form of the landed 0x004DFA35.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)

class CThing;
template std::vector<std::pair<CIntelligentPointer<CThing>, long> >::~vector();
