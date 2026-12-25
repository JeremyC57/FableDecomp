// CVtable_012b34bc::CVtable_012b34bc(void*) -- EH-framed: vtable, argument kept at +0x4, CSingleRowTable member at +0x8 default-constructed out of line
// Leaf: ??0CKeyedRowItem@@QAE@J@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ??0CVtable_012b34bc@@QAE@PAX@Z.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1F7E0, oracle length 78 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[esp+18h] ; lea ecx,[esi+0x8] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset CVtable_012b34bc::`vftable' ; mov [esi+0x4],eax ; call CSingleRowTable::CSingleRowTable ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Built with C++ exceptions enabled (/EHsc). The base has an empty inline destructor (no code,
// but EH state 0 once it is constructed); this class installs its vtable (0x012B34BC), stores the
// argument at +0x4 and default-constructs the member at +0x8 out of line @ 0x00C34AA0.
// One of 8 bodies of this shape.
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_CTORS          // the constructors of the nine item classes: declared, defined in their rows
#include "libpk/CItem.h"

CKeyedRowItem::CKeyedRowItem(long key)
    : m_key(key)
{
}
