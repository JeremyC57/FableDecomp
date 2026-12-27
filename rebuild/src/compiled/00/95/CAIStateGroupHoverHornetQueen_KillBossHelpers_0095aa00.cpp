// CAIStateGroup_HoverHornetQueen::ClearUpBabies() -- gets the creature's boss component (interface type 0xAD) and has it kill its helpers
// Leaf: ?ClearUpBabies@CAIStateGroup_HoverHornetQueen@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095AA00, 81 bytes. Only caller: OnReplace 0x0095AB30, first thing.
// Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb (protected). In Ego_r.pdb's object it stands before OnReplace too, with 102 bytes, and it is the one
//   function of the class without arguments and result that fits: it only passes the job on to CTCBoss::KillHelpers.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined GetTC), CTCBoss::KillHelpers 0x007AF490.
// Shape: the out-parameter GetTC template (as 0x007B9090): type 0xAD tests bit 13 of the
// presence word at +0x34 (`test ch,20h`), the key lives in the `push ecx` slot, the map pointer is a
// named local (esi); on a miss the never-written component local is read from that same slot
// (`mov eax,[esp]`) -- the callee is called on it anyway, so both arms end in the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOSS_KILLHELPERS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ATTACK_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ONREPLACE
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroup_HoverHornetQueen.h"

void CAIStateGroup_HoverHornetQueen::ClearUpBabies()
{
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    boss->KillHelpers();
}
