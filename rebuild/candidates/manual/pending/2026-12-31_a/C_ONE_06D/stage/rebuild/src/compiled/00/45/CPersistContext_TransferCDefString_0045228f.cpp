// CPersistContext::Transfer<CDefString>(CDefString&) -- one-argument transfer helper (member template; see the landed 0x00431061 Transfer<float>):
//   CheckCRC("") (0x00404500, the empty key 0x0122D70E), then the binary load (mode 2) / save (mode 3) switch.
// Leaf: ??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z
//   namepass: one name for 0x0045228F -- its callers call CPersistContext::Transfer<T>; the catalog label
//   "CEngineLightingManager::UpdateShadowScene" / Transfer*_xxx was propagated or descriptive.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER                 // CDefString::TransferBinaryOut, inline: writes TablePos
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)

template <> inline void CPersistContext::Transfer<CDefString>(CDefString& value)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        value.TransferBinaryIn(*PLoadStream);
        break;
    case MODE_SAVE_BINARY:
        value.TransferBinaryOut(*PSaveStream);
        break;
    }
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the member template's instance as the pick-any copy that its callers have. Internal to this unit; never called.
typedef void (CPersistContext::*FunctionPtr)(CDefString&);
FunctionPtr AddressOfFunction() { return &CPersistContext::Transfer<CDefString>; }
}
