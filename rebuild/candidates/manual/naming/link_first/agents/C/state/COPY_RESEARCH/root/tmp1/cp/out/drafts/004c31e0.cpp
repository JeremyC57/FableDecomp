// C3DMeshObject::C3DMeshObject() -- base CBase_0099a2d0(), this vtable, then 3 members zeroed
// Leaf: ??0C3DMeshObject@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C31E0, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; xor eax,eax ; mov dword ptr [esi],offset C3DMeshObject::`vftable' ; mov [esi+0x8],eax ; mov [esi+0xc],eax ; mov [esi+0x40],eax ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBaseClass() @ 0x0099A2D0, this class's vtable (0x01239860, named
// through rtti-vtables.tsv), then Mesh (+0x8, both words) and InversePositionMatrixSetup (+0x40) are zeroed from one cleared register.
// Model: engine/C3DMeshObject.h with FABLE_RETAIL_C3DMESHOBJECT_INLINE (the inline constructor and destructor of the retail unit of
// 0x004C0560); this constructor and the deleting destructor 0x004C3250 are then the compiler's own out-of-line copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#include "engine/C3DMeshObject.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline constructor (the row's leaf), the destructor 0x004C3200 and the deleting
// destructor 0x004C3250. Internal to this unit, never called. 0x004C3250 expands the counted pointer's destructor only when the unit also
// uses the class destructor, which the local object below does.
void EmitMeshObjectConstructor()
{
    C3DMeshObject object;
}
}
