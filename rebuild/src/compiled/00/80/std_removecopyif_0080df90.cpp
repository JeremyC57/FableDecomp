// std::remove_copy_if(std::pair<CIntelligentPointer<CThing>,long>* first, std::pair<CIntelligentPointer<CThing>,long>* last, std::pair<CIntelligentPointer<CThing>,long>* result, CIsFirstElementEqualTo pred) -- copy every (thing, value) pair whose thing is not pred's target to result; returns the new end
// Retail: Fable.exe @ 0x0080DF90, 96 bytes incl. int3 padding (/O2). Callees: CBaseIntelligentPointer::
// GetPItem 0x00A01B50, SetPItem 0x00A01B90, ~CBaseIntelligentPointer 0x00A01C10. Caller 0x0080E2F0: STLport
// `remove_if` inlined (find_if @ 0x0080E060, then this remove_copy_if from the element after the hit), the
// predicate built by value in the argument area (CBaseIntelligentPointer ctor, vtable 0x01238C6C =
// CIntelligentPointer<CThing>, Set/GetPItem).
// Shape: STLport `for (; first != last; ++first) if (!pred(*first)) { *result = *first; ++result; } return
// result;` over 12-byte pair<CIntelligentPointer<CThing>, long> (pointer vptr +0, item +4, long +8): the
// pair's implicit operator= is `SetPItem(GetPItem())` plus the long; the anonymous-namespace predicate
// CIsFirstElementEqualTo holds the target pointer by value and compares GetPItem() of the element's first
// with its own (element evaluated first). The callee destroys its by-value predicate on the single exit
// (the pointer's compiler-generated destructor just calls the base one). /Gr: first=ecx, last=edx,
// result + the 8-byte predicate on the stack (`ret 0Ch`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0080df90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$remove_copy_if@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@PAU12@VCIsFirstElementEqualTo@?A0xe9830ec2@@@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@00VCIsFirstElementEqualTo@?A0xe9830ec2@@@Z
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
