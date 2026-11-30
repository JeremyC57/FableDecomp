// CCachedFile::Close() -- clear the opened and buffer-valid flags (this+0x24 / this+0x25)
// Leaf: ?Close@CCachedFile@@UAEXXZ
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ?Close@CCachedFile@@UAEXXZ (virtual), the spelling the landed out-of-line destructor 0x00826380
//   (`Close();` then the members) binds here; engine/CCachedFile.h declares `virtual void Close();` 0x00A5AFA0 and names the two flags Opened +0x24 /
//   BufferValid +0x25. The row moves onto that header (FABLE_RETAIL_CAFILE, the 0x00A5B210 donor's set); defining a virtual out of line emits no
//   vftable. Was self ?Clear@CCachedFile@@QAEXXZ over a row-local packed view (flag_a / flag_b).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5AFA0, two byte stores and `ret` (thiscall, this = ecx).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CAFILE
#include "engine/CCachedFile.h"

void CCachedFile::Close()
{
    Opened = false;
    BufferValid = false;
}
