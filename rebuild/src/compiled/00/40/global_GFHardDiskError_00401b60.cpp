// GFHardDiskError(const char*) -- the hard-disk error callback: does nothing in the retail build
// Leaf: ?GFHardDiskError@@YIXPBD@Z
// Retail: Fable.exe @ 0x00401B60, 1 byte (`ret`; __fastcall, the message in ecx unused).
// Identity: Ego_r.pdb + FableWin.pdb ?GFHardDiskError@@YIXPBD@Z; the landed GFMain 0x00402510 passes it to
//   CAFile::SetHardDiskErrorCallback / CThreadedFileManager::SetHardDiskErrorCallback (reloc_bindings.tsv binds this spelling there).
// Declaration: as GFMain 0x00402510 declares it (no shared header declares it).
#include "fable_compiler.h"

void __fastcall GFHardDiskError(const char*)
{
}