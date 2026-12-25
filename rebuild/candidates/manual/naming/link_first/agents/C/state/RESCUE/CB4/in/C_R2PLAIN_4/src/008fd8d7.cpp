// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Leaf: ??1CAIStateGroup_MeleeCombatNearbyBase@@UAE@XZ
// CAIStateGroup_MeleeCombatNearbyBase::~CAIStateGroup_MeleeCombatNearbyBase() @ 0x008FD8D7 -- implicit
// Destructor forwarder: destroys the embedded member at +0x14, then tail-jumps
// to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x14]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
// Body: compiler-made member of the class in the shared header; opt-ins as in the landed row 0x008FF9A0
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s", on)
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"

namespace {
void EmitFour(CAIStateGroup_MeleeCombatNearbyBase* p)
{
    p->CAIStateGroup_MeleeCombatNearbyBase::~CAIStateGroup_MeleeCombatNearbyBase();
}
}
