// CVtable_012b3420_Derived_00c1f550::~CVtable_012b3420_Derived_00c1f550() -- EH-framed, novtable: member at +0x8 destroyed, then the inlined empty CVtable_012b3420 destructor stores its vtable
// Leaf: ??1CVtable_012b3420_Derived_00c1f550@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1F550, oracle length 67 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; lea ecx,[esi+0x8] ; mov dword ptr [esp+10h],0 ; call ~member ; mov ecx,[esp+8] ; mov dword ptr [esi],offset CVtable_012b3420::`vftable' ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Built with C++ exceptions enabled (/EHsc). As in family 143: the derived class is abstract
// (`__declspec(novtable)`, so no vtable store of its own), its member at +0x8 is destroyed out
// of line @ 0x00C349C0 under EH state 0, then the inline empty destructor of the intermediate
// base CVtable_012b3420 is inlined (its vtable store 0x012B3420). The derived class cannot be named from the
// body. One of 6 bodies of this shape.
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_TABLES_ONLY
#include "libpk/CItem.h"

struct CVtable_012b3420 {
    virtual void v00();
    ~CVtable_012b3420() { }
};

struct __declspec(novtable) CVtable_012b3420_Derived_00c1f550 : CVtable_012b3420 {
    unsigned char _pad[0x4];
    CSingleRowTable m_member;          // +0x8
    virtual void v00();
    ~CVtable_012b3420_Derived_00c1f550();
};

CVtable_012b3420_Derived_00c1f550::~CVtable_012b3420_Derived_00c1f550()
{
}