// CThingTrackNode::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof(CThingTrackNode) = 0xF0, false), then the out-of-line default constructor
// Leaf: ?Alloc@CThingTrackNode@@SIPAVCClass@@XZ
// Retail: Fable.exe @ 0x00527360, 26 bytes (`xor dl,dl ; mov ecx,0xf0 ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp CThingTrackNode::CThingTrackNode 0x00837C70 ; xor eax,eax ; ret`): `new (false) CThingTrackNode` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingTrackNode@@SIPAVCClass@@XZ; ctor Ego_r.pdb + FableWin.pdb ??0CThingTrackNode@@QAE@XZ (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
//   Preamble: the landed includer CThingTrackNode_FlipTrackDirection_00836DE0.cpp's, plus FABLE_RETAIL_CTHING_OPERATORNEW (CThing::operator new)
//     and FABLE_RETAIL_CTHINGTRACKNODE_CTOR (the existing ctor declaration, 0x00837C70).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_CTOR
#include "fable_string.h"
#include "engine/CThingTrackNode.h"

CClass* __fastcall CThingTrackNode::Alloc()
{
    return new (false) CThingTrackNode;
}