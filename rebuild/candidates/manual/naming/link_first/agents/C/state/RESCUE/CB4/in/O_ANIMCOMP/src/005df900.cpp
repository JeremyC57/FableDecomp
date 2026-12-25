// CAnimComponentStrikeResponseAnim::CAnimComponentStrikeResponseAnim() -- root base count set to 1, own vtable (0x01255828), then the ResponseAnimName CCharString at +8 default-constructed (@ 0x0099E4B0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF900, length 28 bytes.
// Callees: CCharString::CCharString() @ 0x0099E4B0.
// Layout from engine/CAnimComponentStrikeResponseAnim.h (0xc bytes): vptr, +4 unnamed, +8
// ResponseAnimName. The +4 store of 1 precedes the vtable store, so it belongs to an inlined
// base constructor (a counted root whose own vtable store is dead and dropped).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMCOMPONENTSTRIKERESPONSEANIM_CTOR_DECL
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"

CAnimComponentStrikeResponseAnim::CAnimComponentStrikeResponseAnim()
{
}
