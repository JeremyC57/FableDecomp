// CClass_00669230::AssignTarget_00669230(CBaseObject*) -- routes the argument through a temporary CIntelligentPointer<const CThingCreatureBase> into the member pointer at +0xd8
// Leaf: AssignTarget_00669230
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00669230, oracle length 74 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ; lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<const CThingCreatureBase>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ; push eax ; lea ecx,[esi+0xd8] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// A stack CIntelligentPointer<const CThingCreatureBase> (8 bytes: vtable 0x0125AAEC from rtti-vtables.tsv + item; constructed by the
// inlined default ctor over CBaseIntelligentPointer() @ 0x00A01B10) is pointed at the argument
// with SetPItem @ 0x00A01B90, read back with GetPItem @ 0x00A01B50 into the member pointer at
// +0xd8, and destroyed @ 0x00A01C10. The class comes from the manifest label when unique.
// One of 13 bodies of this shape.
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;


struct CClass_00669230 {
    unsigned char _pad[0xd8];
    CBaseIntelligentPointer m_target;      // +0xd8
    void AssignTarget_00669230(CBaseObject* thing);
};

void CClass_00669230::AssignTarget_00669230(CBaseObject* thing)
{
    CIntelligentPointer<const CThingCreatureBase> pointer;
    pointer.SetPItem(thing);
    m_target.SetPItem(pointer.GetPItem());
}