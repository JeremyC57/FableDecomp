// Leaf: ??0CMemoryDataInputStream@@QAE@XZ
// CMemoryDataInputStream::CMemoryDataInputStream() -- base CDataInputStream(), this vtable, then 1 members zeroed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00485400, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CDataInputStream::CDataInputStream ; mov dword ptr [esi],offset CMemoryDataInputStream::`vftable' ; mov [esi+0x18],0 ; mov eax,esi ; pop esi ; ret
// Default constructor: base CDataInputStream() @ 0x00993B20, this class's vtable (0x0123675C, named
// through rtti-vtables.tsv), then the dword member StreamSource at +0x18 is zeroed.
// The class comes from its shared header; the constructor is its inline body.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor()
{
#pragma inline_depth(0)
    void* object = new CMemoryDataInputStream();
#pragma inline_depth()
    return object;
}
}
