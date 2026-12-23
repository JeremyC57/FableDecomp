// 00a50bf0 C3DAnimationStats::GetAllEvents
// Flags: /Gr
// Leaf: ?GetAllEvents@C3DAnimationStats@@QBEXAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z
// The multimap TimingEvents (+0x20) is walked through STLport 4.6 copy() with a back_inserter; the input-iterator __copy is called out of line at
// 0x00A55880. Its copy in this object has that home's code: push_back and the pair conversion expanded, _M_increment (0x004292C0, size-optimized) kept.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_INPUT_NOINLINE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/C3DAnimationStats.h"

void C3DAnimationStats::GetAllEvents(std::vector<std::pair<CCharString, float> >& events) const
{
    events.reserve(TimingEvents.size());
    std::copy(TimingEvents.begin(), TimingEvents.end(), std::back_inserter(events));
}