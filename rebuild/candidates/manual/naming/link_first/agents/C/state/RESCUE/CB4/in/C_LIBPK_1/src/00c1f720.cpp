// CKeyedItem::CKeyedItem(long key) -- EH-framed: class table 0x012B3498, the key kept at +0x4, the CSingleItemTable member at +0x8 default-constructed out of line
// Leaf: ??0CKeyedItem@@QAE@J@Z
// Naming: the class of libpk/CItem.h, whose table is 0x012B3498; CItemAction::CItemAction 0x00C1EE60 calls this constructor by the same name.
//   Descriptive: no PDB covers libpk.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1F720, oracle length 78 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[esp+18h] ; lea ecx,[esi+0x8] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset CKeyedItem::`vftable' ; mov [esi+0x4],eax ; call CSingleItemTable::CSingleItemTable ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Built with C++ exceptions enabled (/EHsc). The base has an empty inline destructor (no code,
// but EH state 0 once it is constructed); this class installs its vtable (0x012B3498), stores the
// argument at +0x4 and default-constructs the member at +0x8 out of line @ 0x00C35170.
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CKeyedItem::CKeyedItem(long key)
    : CItem()
    , m_key(key)
    , m_table()
{
}
