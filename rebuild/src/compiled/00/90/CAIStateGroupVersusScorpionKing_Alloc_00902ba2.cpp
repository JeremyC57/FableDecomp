// CAIStateGroup_VersusScorpionKing::Alloc() -- the AI state-group factory: new CAIStateGroup_VersusScorpionKing (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x0090143E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_VersusScorpionKing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902BA2, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VersusScorpionKing@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_VersusScorpionKing) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_VersusScorpionKing@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090143E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING_ALLOC_DECLS
#include "engine/CAIStateGroupBase.h"      // the class header needs its base header (with FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE) and C3DVector (FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29 names it) included first
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/CAIStateGroup_VersusScorpionKing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VersusScorpionKing::Alloc()
{
    return new CAIStateGroup_VersusScorpionKing;
}