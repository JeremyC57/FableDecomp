// CLHFile::Close() -- release the counted file data (+4) and delete this file object through its virtual destructor
// Leaf: ?DeleteMe@CLHFile@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADD330, length 67 bytes (padded to 80).
// Label correction: the catalog "_Dest_val<..., std::pair<unsigned long, CCountedPointer<CFaction>>>" is propagated.
// The only reference is CLHFile vtable 0x0129F094 slot 3 (rtti-vtables, at 0x0129F0A0); slot 4 is the landed deleting
// destructor 0x00ADD5F0, slots 0 / 2 the landed GetSize 0x00ADD160 / GetMode 0x00ADD190. The slot name is inferred from
// the body (drop the data, then `delete this`), not from a symbol.
// Callees: the count block's destroy (+4, the object at +8 in ecx), operator delete @ 0x00BFE9BC (count block), the
//          virtual destructor (slot 4, `push 1 ; call [edx+10h]`).
// Layout: as the landed CLHFile deleting destructor: LHA::CFile base (vtable 0x0129F06C), m_data {object +4, block +8}.
// Shape: the inline counted-pointer reset nulls the block word before the object word (the destructor order is the
// reverse); `delete this` keeps its null test on `this`, scheduled among the two clears.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of LHA::CFile in Ego_r.pdb and FableWin.pdb, class table 0x0129F094 (engine/CLHFile.h). The self was ?Close@CLHFile@@UAEXXZ.
#include "engine/CLHFile.h"

void CLHFile::DeleteMe()
{
    File.ReleaseData();
    delete this;
}
