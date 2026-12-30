// CVertexStreamFormat::CVertexStreamFormat() -- base CBaseClass(), this vtable, then 3 members zeroed
// Leaf: ??0CVertexStreamFormat@@QAE@XZ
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
#define FABLE_RETAIL_CVERTEXSTREAMFORMAT_CTOR_DECL
#include "engine/CVertexStreamFormat.h"

// Fidelity: scaffolding, not retail
// Emission harness (the form of 0x00A5E650); not a retail function. It defines the implicit destructor before the
// vtable's deleting destructor, which then has it expanded as in 0x00A5E670 (48 bytes). Without it the deleting destructor has 30 bytes and calls ??1CVertexStreamFormat.
namespace {
template <class T> void DestroyDirectly(T* object) { object->T::~T(); }
template void DestroyDirectly<CVertexStreamFormat>(CVertexStreamFormat*);
}
CVertexStreamFormat::CVertexStreamFormat()
    : CBaseClass()
    , DataElements()
{
}
