// CMessageEventFilter_IsOriginatedByThing::CMessageEventFilter_IsOriginatedByThing(const CThing& thing) -- bind the filter to the originator by copying the thing's 64-bit UID (+0x18) into the filter's UID
// Leaf: ??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF2B0, length 18 bytes.
// The second of two byte-identical constructor bodies (0x006AF290 is the constructor of CMessageEventFilter_IsTargettedAtThing). PDB: the filter holds one `ulong64 UID`; CThing's UID is the 64-bit word at +0x18. Shape: `this` copied to eax, the two halves copied through edx/ecx, `ret 4`.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_INLINE
#include "engine/CThing.h"
#include "engine/CMessageEventFilters.h"

// The body is the inline constructor of engine/CMessageEventFilters.h; the retail copy is its pick-any COMDAT, kept here by this file-local use.
namespace {
CMessageEventFilter_IsOriginatedByThing MakeFilter(const CThing& thing) { return CMessageEventFilter_IsOriginatedByThing(thing); }
typedef CMessageEventFilter_IsOriginatedByThing (*MakeFilterPtr)(const CThing&);
MakeFilterPtr AddressOfMakeFilter() { return &MakeFilter; }
}
