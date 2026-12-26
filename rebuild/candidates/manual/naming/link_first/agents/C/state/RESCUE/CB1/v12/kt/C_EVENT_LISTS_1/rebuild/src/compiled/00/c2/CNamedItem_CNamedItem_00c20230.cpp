// CNamedItem::CNamedItem(const CString& name, unsigned long hash) -- EH-framed constructor: the item root (EH state 0), the hashed-item base (vtable 0x012B3474: hash at +4, an 8-byte member at +8 built out of line @ 0x00C35170), then this class's vtable (0x012B3600) and the name copy at +0x10 (CString copy constructor @ 0x00C0DAB0, state 1)
// Leaf: ??0CNamedItem@@QAE@ABVCString@@K@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C20230, oracle length 105 bytes (`ret 8`). Built under /EHsc.
// Naming (sweep1, 2026-10-25): was landed as _unattributed::CIntelligentPointer_00c20230(void* source, void* item);
//   descriptive (no PDB covers this library). Its two callers are CItemAction::CItemAction 0x00C1EEE0 (landed), which
//   runs `new (0x14) CNamedItem(name, name.GetHash())` (push GetHash 0x00C0DBB0 result, push &name, ecx = new block)
//   and declares this constructor as CNamedItem(const CString& name, unsigned long hash), and 0x00C1F046. The same
//   caller builds the 0x10-byte hashed item through 0x00C1F640, which stores vtable 0x012B3474 / hash +4 / the +8
//   member exactly as this body's base part does. 0x00C0DAB0 is the landed CString::CString(const CString&).
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[hash] ; lea ecx,[esi+8] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset base vtable ; mov [esi+4],eax ; call member8 ctor ; mov ecx,[name] ; push ecx ; lea ecx,[esi+0x10] ; mov dword ptr [esp+14h],1 ; mov dword ptr [esi],offset vtable ; call CString copy ctor ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// Two-level EH-framed constructor: the item root (a polymorphic root at +0 with an out-of-line destructor and no
// vtable store of its own (`novtable`), which is what puts the frame in EH state 0 before any member exists -- its
// funclet destroys it on `this` with no offset); the hashed-item base, whose own destructor is out of line too, so
// state 1's funclet destroys the whole base through it rather than the member; and the class itself (vtable,
// state 1, the name constructed from the first argument). `this` is kept in the frame for the unwind funclets.
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_CTORS          // the constructors of the nine item classes: declared, defined in their rows
#include "libpk/CItem.h"

// The hashed item's constructor (0x00C1F640) stands here too: VC7.1 expands it in the named item's, as Fable.exe has it.
CHashedItem::CHashedItem(unsigned long hash)
    : m_hash(hash)
{
}

CNamedItem::CNamedItem(const CString& name, unsigned long hash)
    : CHashedItem(hash), m_name(name)
{
}
