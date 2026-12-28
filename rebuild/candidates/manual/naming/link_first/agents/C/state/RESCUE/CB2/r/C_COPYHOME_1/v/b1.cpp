// Leaf: ?ResetThingReactions@CThingPlayerCreature@@IAEXXZ
// CThingPlayerCreature::ResetThingReactions() -- collect every leaf thing of the search tools' list, clear the intelligent pointer each one keeps at +0xf4, then free the temporary list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AC140, length 182 bytes (192 with padding).
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the STLport list nodes), CThing::GetThingSearchTools @ 0x004C7A50
// (`mov ecx,[0x013B8A1C] ; jmp 0x0051E490`; manifest label "_Cons_val<...>" is propagated),
// CThingSearchTools::GetAllLeafThings<CThing, list<CThing*>, CThingFilter_None> @ 0x006AE830 (manifest: the vector
// instantiation, but the body appends 12-byte list nodes), CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem
// @ 0x00A01B90, GetPItem @ 0x00A01B50, dtor @ 0x00A01C10. CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8.
// Shape: the STLport list built in a local node then stored; CThingCreatureBase::ClearAttackedByCreature (0x006691C0, expanded) per
// element: PLastAttackedByCreature = 0 through a CIntelligentPointer<CThingCreatureBase> temporary; the inline STLport clear and node
// free at the end.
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
