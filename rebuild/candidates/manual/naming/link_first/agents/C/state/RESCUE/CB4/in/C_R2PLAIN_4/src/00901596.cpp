// CAIStateGroup_StealStealableItem::~CAIStateGroup_StealStealableItem() -- implicit destructor: the CIntelligentPointer members at +0x24, +0x1c, +0x14, then the base by tail call
// Leaf: ??1CAIStateGroup_StealStealableItem@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00901596, oracle length 35 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x24] ; call 0x00A01C10 ; lea ecx,[esi+0x1c] ; call 0x00A01C10 ; lea ecx,[esi+0x14] ; call 0x00A01C10 ; mov ecx,esi ; pop esi ; jmp 0x008FD288
// The members are destroyed in reverse declaration order (0x00A01C10 = ~CIntelligentPointer), then the base class (@ 0x008FD288) by tail call.
// Body: compiler-made member of the class in the shared header; opt-ins as in the landed row 0x00901564
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_ALLOC_DECLS
#pragma optimize("s", on)
#include "engine/CAIStateGroup_StealStealableItem.h"

namespace {
void EmitFour(CAIStateGroup_StealStealableItem* p)
{
    p->CAIStateGroup_StealStealableItem::~CAIStateGroup_StealStealableItem();
}
}
