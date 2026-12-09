// C3DAnimationUtil_Derived_012b8d48::C3DAnimationUtil_Derived_012b8d48() -- base C3DAnimationUtil() then this class's vtable
// Leaf: ??0C3DAnimationUtil_Derived_012b8d48@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56810, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call C3DAnimationUtil::C3DAnimationUtil ; mov dword ptr [esi],offset C3DAnimationUtil_Derived_012b8d48::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00C72600 runs, then the compiler stores this class's vtable (0x012B8D48
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// NFB27 run oal (calls-only port; the self and the stand-in derived class are unchanged): the base class is engine/CSalOpenALVoice.h's
//   CSalOpenALVoice (0x88 bytes), so the base-constructor call spells ??0CSalOpenALVoice@@QAE@XZ (0x00C72600; was a stand-in). The
//   stand-in vftable this TU emits carries the CSalOpenALVoice-level slot names (flag F-NFB27-1).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

struct C3DAnimationUtil_Derived_012b8d48 : CSalOpenALVoice {
    C3DAnimationUtil_Derived_012b8d48();
};

C3DAnimationUtil_Derived_012b8d48::C3DAnimationUtil_Derived_012b8d48()
{
}
