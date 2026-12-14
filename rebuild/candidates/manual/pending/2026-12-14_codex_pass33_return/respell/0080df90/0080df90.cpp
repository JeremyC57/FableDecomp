// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$remove_copy_if@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@PAU12@VCIsFirstElementEqualTo@?A0xb469276e@@@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@00VCIsFirstElementEqualTo@?A0xb469276e@@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
typedef CIntelligentPointer<CThing> ThingPointer;
typedef std::pair<ThingPointer,long> Entry;
namespace {
class CIsFirstElementEqualTo {
public:
    ThingPointer Value;
    bool operator()(const Entry& item) const { return item.first==Value; }
};
}
// Inline-budget: the CTCDExplosion loop expands both pair members.
// The separate 00788df0 assignment operator calls the first assignment out of line.
namespace std {
template<> Entry* FABLE_FASTCALL remove_copy_if(Entry* first, Entry* last, Entry* result, CIsFirstElementEqualTo pred)
{
    for (; first!=last; ++first) {
        if (!pred(*first)) {
            result->first=first->first;
            result->second=first->second;
            ++result;
        }
    }
    return result;
}
}
