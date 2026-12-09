// C3DAnimationUtil::C3DAnimationUtil() -- base CIndexBuffer() then this class's vtable
// Leaf: ??0C3DAnimationUtil@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C596A0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CIndexBuffer::CIndexBuffer ; mov dword ptr [esi],offset C3DAnimationUtil::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00C4CF20 runs, then the compiler stores this class's vtable (0x012B8F78
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Base (NFB24 run objctor): the base constructor 0x00C4CF20 is ??0CCodaObject@@QAE@XZ on engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_CTOR; SDK 2.10
//   Object.obj, byte-identical COMDAT), in place of the row-local stand-in base. Calls-only port: this row's self is unchanged.
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"

struct C3DAnimationUtil : CCodaObject {
    virtual ~C3DAnimationUtil();           // this class has its own vtable
    C3DAnimationUtil();
};

C3DAnimationUtil::C3DAnimationUtil()
    : CCodaObject()
{
}