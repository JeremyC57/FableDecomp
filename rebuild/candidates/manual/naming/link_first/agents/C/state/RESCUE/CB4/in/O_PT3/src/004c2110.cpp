// C3DOrientationInterpolator::C3DOrientationInterpolator() -- base CBase() then this class's vtable
// Leaf: ??0C3DOrientationInterpolator@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2110, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov dword ptr [esi],offset C3DOrientationInterpolator::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2D0 runs, then the compiler stores this class's vtable (0x01239824
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Inline: the PDBs (FableWin (one PDB)) have it in tc_graphic_appearance.obj, and retail has it expanded in 0x00BD92E0 and 0x00B9E8C0, which belongs to other objects;
//   so it is an inline function of its class, from the shared header, and a pick-any COMDAT here.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#include "engine/C3DOrientationInterpolator.h"

// Emitter: VC7.1 puts the pick-any copy of an inline constructor into an object only where code uses it; this file-local helper is that use, nothing more (not retail's).
namespace {
void* MakeOne()
{
    return new C3DOrientationInterpolator;
}
}
