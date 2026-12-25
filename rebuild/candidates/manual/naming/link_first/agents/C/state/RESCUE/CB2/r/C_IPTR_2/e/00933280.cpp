// CClass_00933280::AssignTarget_00933280(CBaseObject*) -- routes the argument through a temporary CIntelligentPointer<CThingAICreature> into the member pointer at +0xdc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00933280, oracle length 74 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ; lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<CThingAICreature>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ; push eax ; lea ecx,[esi+0xdc] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// A stack CIntelligentPointer<CThingAICreature> (8 bytes: vtable 0x0123E7E0 from rtti-vtables.tsv + item; constructed by the
// inlined default ctor over CBaseIntelligentPointer() @ 0x00A01B10) is pointed at the argument
// with SetPItem @ 0x00A01B90, read back with GetPItem @ 0x00A01B50 into the member pointer at
// +0xdc, and destroyed @ 0x00A01C10. The class comes from the manifest label when unique.
// One of 17 bodies of this shape.
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingAICreature;


struct CClass_00933280 {
    unsigned char _pad[0xdc];
    CBaseIntelligentPointer m_target;      // +0xdc
    void AssignTarget_00933280(CBaseObject* thing);
};

void CClass_00933280::AssignTarget_00933280(CBaseObject* thing)
{
    CIntelligentPointer<CThingAICreature> pointer;
    pointer.SetPItem(thing);
    m_target.SetPItem(pointer.GetPItem());
}