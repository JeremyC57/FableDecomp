// CBankFileAsync::SetNonCached(bool non_cached) -- does nothing in this build: `ret 4`, the flag is ignored (Ego_r stores nothing either: 3 bytes)
// Leaf: ?SetNonCached@CBankFileAsync@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5230, 3 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb 0x00B292A0 (3 bytes) and FableWin.pdb 0x02FF6990 ?SetNonCached@CBankFileAsync@@QAEX_N@Z, from lib_bank_file_async.obj in all three PDBs. In retail it
//   stands between CBankFileAsync::OpenFileReadWrite 0x009D5200 and SetEnableFailureHandling 0x009D5240, and every caller passes one bool on a CBankFileAsync:
//   0x009FD621, 0x00A27341, 0x00A42BBE, 0x00B2CF14, 0x00B2CF29, 0x00B2CF3E, 0x00B3ECD2, 0x00B4243C.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_SETNONCACHED
#include "engine/CBankFileAsync.h"

void CBankFileAsync::SetNonCached(bool)
{
}
