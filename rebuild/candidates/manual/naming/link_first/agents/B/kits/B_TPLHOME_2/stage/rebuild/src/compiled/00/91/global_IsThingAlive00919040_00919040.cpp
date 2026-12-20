// IS_THING_ALIVE<CIntelligentPointer<CThingMarker> >(const CIntelligentPointer<CThingMarker>& thing) -- not null and not dead
// Leaf: ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingMarker@@@@@@YI_NABV?$CIntelligentPointer@VCThingMarker@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00919040, oracle length 36 bytes, __fastcall (the reference in ecx).
// Retail bytes:  push esi ; mov esi,ecx ; call GetPItem ; test eax,eax ; je F ; mov ecx,esi ; call GetPItem ; test byte ptr [eax+91h],1 ; jne F ; mov al,1 ; pop esi ; ret ; F: xor al,al ; pop esi ; ret
// Identity (FableWin.pdb ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingMarker@@@@@@YI_NABV?$CIntelligentPointer@VCThingMarker@@@@@Z):
//   its caller CAIStateGroup_Drunk::Update 0x00922860 (the village marker loop) spells this instance and emits the same pick-any copy.
// Shape: engine/ThingAlive.h's IS_THING_ALIVE<T> kept out of line (FABLE_RETAIL_IS_THING_ALIVE_NOINLINE): GetPItem 0x00A01B50 twice
//   through the inline Get / operator-> of engine/CIntelligentPointer.h, CThing::IsDead the dead bit (+0x91 & 1). Explicitly
//   instantiated: the template COMDAT is this row's pick-any home, comdat_cmp IDENTICAL to 0x00922860's copy.
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#include "engine/CThing.h"
#include "engine/CThingMarker.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
template bool FABLE_FASTCALL IS_THING_ALIVE<CIntelligentPointer<CThingMarker> >(const CIntelligentPointer<CThingMarker>&);
