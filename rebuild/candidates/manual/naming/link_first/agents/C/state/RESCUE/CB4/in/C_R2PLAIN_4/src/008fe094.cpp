// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Leaf: ??1CAIStateGroup_MinionReactToCrime@@UAE@XZ
// CAIStateGroup_MinionReactToCrime::~CAIStateGroup_MinionReactToCrime() @ 0x008FE094 -- implicit
// Destructor forwarder: destroys the embedded member at +0x1b, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x1b]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
// Body: compiler-made member of the class in the shared header; opt-ins as in the landed row 0x009028E3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_R1_IMPLICIT_DTOR
#include "engine/CIntelligentPointer.h"
#include <stddef.h>
#include "fable_compiler.h"
#pragma optimize("s", on)
#include "engine/CAIStateGroup_MinionReactToCrime.h"

namespace {
void EmitFour(CAIStateGroup_MinionReactToCrime* p)
{
    p->CAIStateGroup_MinionReactToCrime::~CAIStateGroup_MinionReactToCrime();
}
}
