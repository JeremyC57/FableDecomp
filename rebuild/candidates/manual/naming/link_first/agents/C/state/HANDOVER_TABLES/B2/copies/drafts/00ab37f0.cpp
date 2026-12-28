// CVertexStreamFormat::CVertexStreamFormat() -- base CBase_0099a2d0(), this vtable, then 3 members zeroed
// Leaf: ??0CVertexStreamFormat@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB37F0, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; xor eax,eax ; mov dword ptr [esi],offset CVertexStreamFormat::`vftable' ; mov [esi+0x4],eax ; mov [esi+0x8],eax ; mov [esi+0xc],eax ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBaseClass() @ 0x0099A2D0, this class's vtable (0x0129D578, named
// through rtti-vtables.tsv), then the 3 consecutive dword members at +0x4..+0xc
// are zeroed from one cleared register. The vtable store comes BEFORE the stores only when the zeroed
// members belong to an embedded member object whose inline constructor is inlined here (a plain
// init list or body assignment sinks the vtable store below them). The member is DataElements, a
// CArray<CDataElement> (Ego_r.pdb), whose three pointers are zeroed. One of 7 bodies.
#include "engine/CArray.h"                             // CArray<T>: the 12-byte STLport vector
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

class CVertexStreamFormat : public CBaseClass { public:
    class CDataElement { public:           // 8 bytes
        unsigned long Register;            // +0x00
        long          DataType;            // +0x04 (EVertexStreamDataType)
    };
    CArray<CDataElement> DataElements;     // +0x04
    CVertexStreamFormat();
};

// Fidelity: scaffolding, not retail
// Emission harness (the form of 0x00A5E650); not a retail function. It defines the implicit destructor before the
// vtable's deleting destructor, which then has it expanded as in 0x00A5E670 (48 bytes).
namespace {
template <class T>
struct CImplicitDestructorEmission {
    static void Destroy(T* object) { object->T::~T(); }
};
template struct CImplicitDestructorEmission<CVertexStreamFormat >;
}
CVertexStreamFormat::CVertexStreamFormat()
    : CBaseClass()
    , DataElements()
{
}