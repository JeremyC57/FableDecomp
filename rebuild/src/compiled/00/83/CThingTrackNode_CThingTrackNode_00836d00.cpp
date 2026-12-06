// CThingTrackNode::~CThingTrackNode() -- restore the CThingTrackNode vptr, destroy TrackName (+0xE8), then tail-call ~CThingGameObject
// Leaf: ??1CThingTrackNode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00836D00, 23 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+0E8h] ; mov [esi],0x01272CE4 ;
//   call 0x0099EAE0 ; mov ecx,esi ; pop esi ; jmp 0x00838A00. Called by nothing in the image by rel32: retail's ??_GCThingTrackNode 0x00838500
//   (the same TU, vftable 0x01272CE4 slot 0) inlines it.
// Port (agent BEH25, 2026-12-06, the 0x00837C70 unit): the local CCharString / CThingGameObject / CThingTrackNode models -> the shared headers.
//   Ego_r.pdb (0x0082A860) + FableWin.pdb (0x027FD180) ??1CThingTrackNode@@UAE@XZ (public virtual, user-declared) on engine/CThingTrackNode.h
//   FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES; the base call binds Ego_r + FableWin ??1CThingGameObject@@UAE@XZ 0x00838A00 (_OVERRIDES of
//   engine/CThingGameObject.h), the member call ??1CCharString@@QAE@XZ 0x0099EAE0. The opt-in set is the ctor row 0x00837C70's, so both TUs see
//   one CThingTrackNode definition. This TU also emits ??_7CThingTrackNode and the ??_GCThingTrackNode the thin row 0x00838500 names (the
//   destructor inlined, as retail's).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES
#include "fable_string.h"
#include "engine/CThingTrackNode.h"

CThingTrackNode::~CThingTrackNode()
{
}
