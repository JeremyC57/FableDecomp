// CAIStateGroup_HoverHornetQueen::OnReplace() -- has the queen's babies killed, then empties the list of circle markers
// Leaf: ?OnReplace@CAIStateGroup_HoverHornetQueen@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095AB30, 26 bytes; slot 10 of the class table 0x0128D484.
// Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
// Callees: ClearUpBabies 0x0095AA00; vector<CIntelligentPointer<CThing> >::erase(first, last) 0x004AC0F0, from the inlined clear().
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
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
#include "engine/CAIStateGroup_HoverHornetQueen.h"

template <> CIntelligentPointer<CThing>* std::vector<CIntelligentPointer<CThing> >::erase(CIntelligentPointer<CThing>* first,
                                                                                         CIntelligentPointer<CThing>* last);   // 0x004AC0F0

void CAIStateGroup_HoverHornetQueen::OnReplace()
{
    ClearUpBabies();
    CircleMarkers.clear();
}
