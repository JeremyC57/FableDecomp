// CAIStateGroup_MinionFindPersonalSpace::IsRunnable() -- when the creature's personal space is being invaded, search the rough box of the personal-space radius around it for the invader and latch the first one found
// Leaf: ?IsRunnable@CAIStateGroup_MinionFindPersonalSpace@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092E950, length 308 bytes (+ int3 padding).
// Callees: IsSpaceInvader(const CThingCreatureBase&) const @ 0x0092E890, CThingPhysical::PeekPos @ 0x006A4D00
// (+0x60 sub-object + 0xc; manifest "DoSizeof" is propagated), CThingCreatureBase::GetPersonalSpaceRadius @ 0x00661CC0 (static, `fld [g] ; ret`), CThing::GetPos @ 0x004C73D0, __ftol2 @ 0x00BFEA70 (x3),
// CAIStateGroupBase::GetWorld @ 0x008FCFC0, the world's thing-search tools (+0x20) GetAllThingsInRoughArea<CThingCreatureBase> @ 0x00725F10,
// free @ 0x00BFEA14 (the vector block), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0123E7D8).
// Shape: the box is built by a centre/radius C2DBoxI constructor from the truncated position and the truncated radius
// (x and y then become the far corner in place); the result is a std::vector<CThingCreatureBase*>; the loop re-reads `last` each pass and returns from inside. The PCreature reads go through the inline
// GetCreature() accessor; GetWorld() runs before the argument pushes.
// The search is the shared CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase> 0x00725F10, whose body is visible as in retail: `found` does not escape (its
// start stays in ebx across the loop, the zero stays in ebp). The box centre is C3DVector::ToC2DCoordI (FableWin.pdb); with the two conversions written in place the
// register of the far corner differs (309 v 308 bytes). The filter, box and search sit in a nested block: VC7.1 packs escaped locals by lexical scope, so
// the latch temporary in the loop then shares the filter's frame slot as in retail.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_OVERRIDES
// Inline-budget: noinline (shared-header switch _STLP_VECTOR_OVERFLOW_OUTOFLINE) -- _M_insert_overflow in the copy of 0x00725F10, which calls it in Fable.exe.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
#include "stlport/fable_containers.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionFindPersonalSpace.h"

bool CAIStateGroup_MinionFindPersonalSpace::IsRunnable()
{
    if (IsSpaceInvader(GetCreature())) {
        GetCreature().PeekPos();                    // retail evaluates the position (result unused) before the static radius getter
        float radius = CThingCreatureBase::GetPersonalSpaceRadius();
        std::vector<CThingCreatureBase*> found;
        {
            CThingFilter_IsNot notSelf(GetCreature());
            C2DBoxI box(GetCreature().GetPos().ToC2DCoordI(), (long)radius);
            GetWorld().GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(box, notSelf, found);
        }
        for (std::vector<CThingCreatureBase*>::iterator it = found.begin(); it != found.end(); ++it) {
            CThingCreatureBase* creature = *it;
            if (IsSpaceInvader(*creature)) {
                PThingCreature = creature;
                return true;
            }
        }
    }
    return false;
}
