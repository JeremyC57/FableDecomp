// CAIStateGroup_FollowPlayer::Alloc() -- the AI state-group factory: new CAIStateGroup_FollowPlayer (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00900412 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_FollowPlayer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902644, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_FollowPlayer@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_FollowPlayer) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_FollowPlayer@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900412.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_FOLLOWPLAYER
#define FABLE_RETAIL_CAISTATEGROUP_FOLLOWPLAYER_ALLOC_DECLS
#include "engine/CAIStateGroup_FollowPlayer.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_FollowPlayer::Alloc()
{
    return new CAIStateGroup_FollowPlayer;
}