// CAIStateGroup_TavernServer::Alloc() -- the AI state-group factory: new CAIStateGroup_TavernServer (operator new 0x00BFEA1A, 0x9c bytes), then a tail jump to the out-of-line default constructor 0x009016D9 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_TavernServer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902BE4, 25 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_TavernServer@@SIPAVCAIStateGroupBase@@XZ; push 0x9c = sizeof(CAIStateGroup_TavernServer) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_TavernServer@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009016D9.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_ALLOC_DECLS
#include "engine/CAIStateGroup_TavernServer.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_TavernServer::Alloc()
{
    return new CAIStateGroup_TavernServer;
}