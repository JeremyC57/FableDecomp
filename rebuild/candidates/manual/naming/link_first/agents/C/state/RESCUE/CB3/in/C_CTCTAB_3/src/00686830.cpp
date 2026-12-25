// CTCBase::~CTCBase() -- the component base destructor: this class's vtable back in place, then the CBaseClassNonCopyable base destructor (tail jump)
// Leaf: ??1CTCBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00686830, 11 bytes: mov dword ptr [ecx],0x0125BE0C ; jmp 0x0099A300.
// Identity (catalog CTCBase::~CTCBase already; the landed source was a `struct C` stand-in emitting "??1CChunkedFileChunk@";
//   FINDINGS chunk 478 "0x686830 = ~CTCBase (not ~CChunkedFileChunk)"): vtable 0x0125BE0C is CTCBase (rtti-vtables.tsv; the
//   landed CTCBase::CTCBase(CThing&) 0x00686800 stores the same one), 0x0099A300 is ~CBaseClassNonCopyable (sweep2:
//   protected virtual, `MAE`), Ego_r.pdb ??1CTCBase@@UAE@XZ; component destructors tail-jump here after their members
//   (e.g. ~CTCCreatureItemLevitationBase 0x004DE6ED destroys its list<CThing*> and jumps to 0x00686830).
// TU: the constructor 0x00686800 stands in front of the destructor in Fable.exe. With both in one file the deleting destructor 0x00687050 beside the class table takes the
//   destructor in line (36 bytes), as Fable.exe has it.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

CTCBase::CTCBase(CThing& parent_thing)
    : CBaseClassNonCopyable()
    , ParentThing(&parent_thing)
    , ToBeRemoved(false), IsInGlobalUpdateTCs(false)
{
}

CTCBase::~CTCBase()
{
}
