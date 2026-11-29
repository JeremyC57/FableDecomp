// CPhysicsMeshObject::CPhysicsMeshObject() -- base CBase_0099a2d0(), this vtable, then 1 members zeroed
// Leaf: ??0CPhysicsMeshObject@@QAE@XZ
// Option S owner (NF500 vtunit, R499-6): 0x006A6BA0 CPhysicsMeshObject::`scalar deleting destructor' (??_GCPhysicsMeshObject@@UAEPAXI@Z) is the pick-any COMDAT
//   this TU emits beside the vftable; it is graded as the thin row 00/6a/CPhysicsMeshObject_scalardeletingdestructor_006a6ba0.cpp.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A6B80, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov dword ptr [esi],offset CPhysicsMeshObject::`vftable' ; mov [esi+0x4],0 ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBaseClass() @ 0x0099A2D0, this class's vtable (0x0125D084, named
// through rtti-vtables.tsv), then the 1 consecutive dword members at +0x4..+0x4
// are zeroed. The vtable store comes BEFORE the stores only when the zeroed
// members belong to an embedded member object whose inline constructor is inlined here (a plain
// init list or body assignment sinks the vtable store below them). Member types are not recoverable from the
// body (any 4-byte scalar or pointer); `long` models them. One of 10 bodies.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

struct SZeroed {                        // the zeroed block is one embedded member object
    long m_00;                          // +0x4
    SZeroed() : m_00(0) { }           // inlined into every constructor that embeds it
};

class CPhysicsMeshObject : public CBaseClass { public:
    SZeroed m_data;                        // +0x4
    CPhysicsMeshObject();
    virtual ~CPhysicsMeshObject();                // NF500 vtunit (R499-6): declared only; ??1CPhysicsMeshObject@@UAE@XZ is its own row (0x00A127D0)
};

CPhysicsMeshObject::CPhysicsMeshObject()
    : CBaseClass()
    , m_data()
{
}