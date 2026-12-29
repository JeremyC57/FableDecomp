// Leaf: ?AssignTarget_008abc90@CClass_008abc90@@QAEXPAVCBaseObject@@@Z
// CClass_008abc90::AssignTarget_008abc90(CBaseObject*) -- routes the argument through a temporary CIntelligentPointer<CThing> into the member pointer at +0xec
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABC90, oracle length 74 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ; lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<CThing>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ; push eax ; lea ecx,[esi+0xec] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// A stack CIntelligentPointer<CThing> (8 bytes: vtable 0x01238C6C from rtti-vtables.tsv + item; constructed by the
// inlined default ctor over CBaseIntelligentPointer() @ 0x00A01B10) is pointed at the argument
// with SetPItem @ 0x00A01B90, read back with GetPItem @ 0x00A01B50 into the member pointer at
// +0xec, and destroyed @ 0x00A01C10. The class comes from the manifest label when unique.
// One of 17 bodies of this shape.
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;


struct CClass_008abc90 {
    unsigned char _pad[0xec];
    CBaseIntelligentPointer m_target;      // +0xec
    void AssignTarget_008abc90(CBaseObject* thing);
};

void CClass_008abc90::AssignTarget_008abc90(CBaseObject* thing)
{
    CIntelligentPointer<CThing> pointer;
    pointer.SetPItem(thing);
    m_target.SetPItem(pointer.GetPItem());
}