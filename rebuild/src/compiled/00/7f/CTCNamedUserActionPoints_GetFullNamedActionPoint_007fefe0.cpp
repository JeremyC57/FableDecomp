// CTCNamedUserActionPoints::GetFullNamedActionPoint(CThing& thing, CCharString name, long& index, long start) -- remember the user, then from `start` find the first action point whose name contains `name` and that is not in the free list (in use); returns its index
// Leaf: ?GetFullNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@VCCharString@@AAJJ@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FEFE0, 216 bytes (`ret 10h`; the name by value, destroyed by the callee).
// Callees: CBaseIntelligentPointer() @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / ~ @ 0x00A01C10 (PThing assigned
//   from a converting temporary, as the landed GetFreeActionPoint 0x007FEDE0), strstr @ 0x00BFEB3A, SGI __find<long*> @ 0x0050E540
//   (__fastcall; the landed same-TU body of GetFreeActionPoint), ~CCharString @ 0x0099EAE0.
// Layout: the landed same-TU GetFreeActionPoint model (CTCUserActionPointBase: free list +0x0c, blocked +0x18, count +0x24,
//   PThing +0x2c); CTCNamedUserActionPoints Names (vector<CCharString>) +0x34.
// Shape: the index is a new local copied from `start` (homed in the dead `thing` slot, its address is find's value); the element is a
//   named const reference (its address is formed before the name's text); strstr of the two texts (retail CCharString
//   GetAsCharArray), then the free-list find.
// B_SH_FIND_LONG (2026-12-22): the row is ported to engine/CTCNamedUserActionPoints.h and the shared std::find. Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCNamedUserActionPoints.h"
extern "C" char* __cdecl strstr(const char* s, const char* find);   // 0x00BFEB3A (CRT)

bool CTCNamedUserActionPoints::GetFullNamedActionPoint(CThing& thing, CCharString name, long& index, long start)
{
    PThing = CIntelligentPointer<CThing>(&thing);
    for (long i = start; i < NumberOfActionPoints; ++i) {
        const CCharString& element = Names[i];
        if (strstr(element.GetAsCharArray(), name.GetAsCharArray())) {
            std::vector<long>::iterator last = FreeActionPointIndexes.end();
            if (std::find(FreeActionPointIndexes.begin(), last, i) == last) {
                index = i;
                return true;
            }
        }
    }
    return false;
}