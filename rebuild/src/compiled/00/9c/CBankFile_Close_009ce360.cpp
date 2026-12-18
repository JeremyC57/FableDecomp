// Leaf: ?Close@CBankFile@@UAEXXZ
// CBankFile::Close() -- the virtual close: closes the bank's entries (a tail `jmp` to CloseEntries 0x009CD850, `this` still in ecx)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CE360, 5 bytes; Ego_r.pdb / FableWin.pdb ?Close@CBankFile@@UAEXXZ (virtual; RTTI vtable slot).
// Header port (kit P2_BF_2): defined on the shared engine/CBankFile.h (STATICBLOCKS_TEXTURE_HELPERS declares the virtual Close, CLOSEENTRIES
// the private ?CloseEntries@CBankFile@@AAEXXZ). Was the free `extern "C" CBankFile_Close` forwarder to ForwardTarget_009cd850.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CLOSEENTRIES
#include "engine/CBankFile.h"

void CBankFile::Close()
{
    CloseEntries();
}
