// CThingPlayerCreature::ResetThingReactions() -- for every AI creature that thing scans see: forget which creature attacked it last
// Leaf: ?ResetThingReactions@CThingPlayerCreature@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AC140, length 182 bytes (192 with padding).
// Callees: malloc 0x00BFEA0E and free 0x00BFEA14 (the nodes of the STLport list), CThing::GetThingSearchTools 0x004C7A50,
//   CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None> 0x006AE830 (the spelling of FableWin.pdb),
//   CBaseIntelligentPointer: ctor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, dtor 0x00A01C10.
// Shape: CThingCreatureBase::ClearAttackedByCreature (0x006691C0, expanded) per element: PLastAttackedByCreature (+0xF4) = 0 through a
//   CIntelligentPointer<CThingCreatureBase> temporary (vtable 0x0123E7D8); the list's inline clear and the free of its node at the end.
// The unused copy of the called template in this object has the bytes of 0x006AE830.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGCREATUREBASE_CLEARATTACKEDBY_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_RESETTHINGREACTIONS
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"

void CThingPlayerCreature::ResetThingReactions()
{
    std::list<CThingAICreature*> things;
    GetThingSearchTools().GetAllLeafThings<CThingAICreature>(CThingFilter_None(), things);
    for (std::list<CThingAICreature*>::iterator it = things.begin(); it != things.end(); ++it)
        (*it)->ClearAttackedByCreature();
}
