// CThingFilter_IsNotList::operator()(const CThing* thing) -- true when the thing is not in the filter's exclusion list (a raw CThing* vector, else a CIntelligentPointer<CThing> vector)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7EB0, length 128 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
// Layout: PDB CThingFilter_IsNotList { vector<const CThing*>* PNotList (+0); vector<CIntelligentPointer<CThing> >* PNotList2 (+4); };
// STLport vector { _M_start, _M_finish, _M_end_of_storage }; CIntelligentPointer is 8 bytes (vptr + item), hence `sar 3`.
// Shape: each arm takes the element count into an int local once (`sub ; sar`, signed `jle`), then an index loop
// using operator[] as `*(begin() + i)`: the first arm strength-reduces to a cursor, the second re-reads begin()
// after every GetPItem call (`lea ecx,[eax+edi*8]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/006a7eb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_IsNotList@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_IsNotList.h"

bool CThingFilter_IsNotList::operator()(const CThing& thing) const
{
    if (PNotList) {
        int count = PNotList->size();
        for (int i = 0; i < count; ++i) {
            if ((*PNotList)[i] == &thing) return false;
        }
        return true;
    }
    int count = PNotList2->size();
    for (int i = 0; i < count; ++i) {
        if ((*PNotList2)[i].Get() == &thing) return false;
    }
    return true;
}
