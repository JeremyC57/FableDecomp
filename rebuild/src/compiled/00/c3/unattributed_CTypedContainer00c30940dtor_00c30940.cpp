// CTypedContainer_00c30940::~CTypedContainer_00c30940() -- EH-framed destructor: every item the container still yields (virtual slot 11) is removed (virtual slot 8) and deleted (its member at +4 destroyed out of line @ 0x00C0BA40, then the global operator delete @ 0x00BFE9BC, null-checked), then the container base's vtable (0x012B4CC0) is stored, its map member at +8 destroyed out of line (@ 0x00C19250, state 1) and the root vtable (0x012B1AB0) stored by the inlined root destructor
// Vendor naming wave V1 (one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CMap_00c30940@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C30940, oracle length 136 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov eax,[esi] ; mov dword ptr [esp+14h],0 ; call [eax+2Ch] ; mov edi,eax ; test edi,edi ; je done ; loop: mov edx,[esi] ; push edi ; mov ecx,esi ; call [edx+20h] ; test edi,edi ; je next ; lea ecx,[edi+4] ; call ~CMember ; push edi ; call operator delete ; add esp,4 ; next: mov eax,[esi] ; mov ecx,esi ; call [eax+2Ch] ; mov edi,eax ; test edi,edi ; jne loop ; done: mov dword ptr [esi],offset vtable ; lea ecx,[esi+8] ; mov dword ptr [esp+14h],1 ; call ~CMap ; mov ecx,[esp+0Ch] ; mov dword ptr [esi],offset rootvtable ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// The sibling of the drain-loop destructors landed at 0x00C3AC40 / 0x00C3B1D0 with an item type
// whose implicit destructor is non-trivial (so `delete item` is null-checked and inlines the
// member destructor). The manifest label is propagated; the classes are named by address.
#include "fable_compiler.h"
class CString { public:
    unsigned char _body[4];
    ~CString();                   // 0x00C0BA40
};

struct CItem_00c30940 {
    long m_key;                            // +0
    CString m_member;             // +4
};

struct CContainerBase_00c30940 {           // vtable 0x012B1AB0
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Remove(CItem_00c30940* item);   // slot 8
    virtual void v09(); virtual void v10();
    virtual CItem_00c30940* Next();        // slot 11
    long m_count;                          // +4
    FABLE_FORCEINLINE CItem_00c30940* NextItem() { return Next(); }          // keeps the call virtual inside the destructor
    FABLE_FORCEINLINE void RemoveItem(CItem_00c30940* item) { Remove(item); }
    ~CContainerBase_00c30940() { }
};

// Binder port (NFB16 pkctr, 2026-12-08): the tree member is the shared libpk/PKCTRRedblackTree.h class (was a local
//   non-virtual model of the same name); its out-of-line destructor 0x00C19250 is called directly as ??1PKCTRRedblackTree@@UAE@XZ
//   (was ??1PKCTRRedblackTree@@QAE@XZ).
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRRedblackTree.h"

struct CContainer_00c30940 : CContainerBase_00c30940 {   // vtable 0x012B4CC0
    PKCTRRedblackTree m_map;                   // +8
    ~CContainer_00c30940() { }
};

struct __declspec(novtable) CTypedContainer_00c30940 : CContainer_00c30940 {
    ~CTypedContainer_00c30940();
};

CTypedContainer_00c30940::~CTypedContainer_00c30940()
{
    CItem_00c30940* item = NextItem();
    while (item) {
        RemoveItem(item);
        delete item;
        item = NextItem();
    }
}