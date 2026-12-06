// DoDirtyDisc() -- the dirty-disc error callback: does nothing in the retail build
// Leaf: ?DoDirtyDisc@@YIXXZ
// Retail: Fable.exe @ 0x0041A710, 1 byte (`ret`, __fastcall).
// Identity: Ego_r.pdb + FableWin.pdb ?DoDirtyDisc@@YIXXZ; the landed GFMain 0x00402510 passes it to CAFile::SetErrorCallback /
//   CThreadedFileManager::SetErrorCallback (reloc_bindings.tsv binds this spelling there).
// Declaration: as GFMain 0x00402510 declares it (no shared header declares it).
#include "fable_compiler.h"

void __fastcall DoDirtyDisc()
{
}