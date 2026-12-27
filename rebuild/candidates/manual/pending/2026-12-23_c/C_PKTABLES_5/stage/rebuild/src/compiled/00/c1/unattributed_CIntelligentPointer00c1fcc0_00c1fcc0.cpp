// CNamedRowItem::CNamedRowItem(const CString& name, unsigned long hash) -- EH-framed constructor: empty destructible base (EH state 0), item pointer at +4, 16-byte member at +8 built out of line (@ 0x00C34AA0), own vtable, then the member at +0x18 built from the first argument (@ 0x00C0DAB0, state 1)
// Leaf: ??0CNamedRowItem@@QAE@ABVCString@@K@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ??0CIntelligentPointer_00c1fcc0@@QAE@PAX0@Z.
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C34AA0 ??0CSingleRowTable@@QAE@XZ (was ??0CMember8@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1FCC0, oracle length 105 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[item] ; lea ecx,[esi+8] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset base vtable ; mov [esi+4],eax ; call member8 ctor ; mov ecx,[source] ; push ecx ; lea ecx,[esi+0x18] ; mov dword ptr [esp+14h],1 ; mov dword ptr [esi],offset vtable ; call memberN ctor ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// Two-level EH-framed constructor: the base class (a polymorphic root at +0 with an out-of-line
// destructor and no vtable store of its own (`novtable`), which is what puts the frame in EH state 0
// before any member exists -- its funclet destroys it on `this` with no offset; the base's own
// destructor is out of line too, so state 1's funclet destroys the whole
// base through it rather than the member; its own vtable; the item
// pointer at +4; a 16-byte member at +8 default-constructed out of line @ 0x00C34AA0) and the
// class itself (vtable, state 1, the member at +0x18 constructed from the first argument @
// 0x00C0DAB0). `this` is kept in the frame for the unwind funclets. Built under /EHsc (the
// `__ehhandler` is not compared; the funclets land through the funclet pass). The manifest
// label names the class; the member types are opaque. One of 4 bodies of this shape.
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_CTORS          // the constructors of the nine item classes: declared, defined in their rows
#include "libpk/CItem.h"

// The hashed item's constructor (0x00C1FA20) stands here too: VC7.1 expands it in the named item's, as Fable.exe has it.
CHashedRowItem::CHashedRowItem(unsigned long hash)
    : m_hash(hash)
{
}

CNamedRowItem::CNamedRowItem(const CString& name, unsigned long hash)
    : CHashedRowItem(hash), m_name(name)
{
}
