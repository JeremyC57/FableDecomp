// CPersistContext::Transfer<long>(const char* name, long& value) -- the named transfer with the type's default value:
//   Transfer(name, value, GetDefaultVal<long>()) (the default 0 in a stack slot)
// Leaf: ??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004110B0, 32 bytes, thiscall, `ret 8`: the default 0 stored in the dead context slot, then
//   call ??$Transfer@J@CPersistContext@@QAEXPBDAAJABJ@Z 0x00410BE0 (landed, agentNF19).
// Identity (LF21; was the stand-in ?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z, shared with 0x005D8C6A): Ego_r.pdb / FableWin.pdb
//   ??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z (the member template engine/CPersistContext.h names under
//   FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS; Ego_r 0x0040D2E0). The landed callers 0x0057E2F1, 0x0065CE9B and CScriptDef::Transfer
//   0x00F2D6E0 bind this spelling here (curbind, current sha); the symbol map gives the same name (P1, cf); the Ego_r neighbour order
//   (user_profile_manager.obj, Transfer<unsigned long> the same size next to it) agrees. Body unique among the open rows.
// Shape: the shared header's inline body (FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS + _GETDEFAULTVAL_BODY over engine/CPersistTraits.h, the
//   landed 0x00F2D6E0 opt-ins), explicitly instantiated.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataInputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template void CPersistContext::Transfer<long>(const char*, long&);
