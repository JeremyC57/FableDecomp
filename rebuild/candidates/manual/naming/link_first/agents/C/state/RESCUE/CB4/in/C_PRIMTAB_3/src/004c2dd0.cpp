// C3DAnimationBlendState::C3DAnimationBlendState() -- base CBaseClass(), own vtable, then Data = 0
// Leaf: ??0C3DAnimationBlendState@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2DD0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov dword ptr [esi],offset C3DAnimationBlendState::`vftable' ; mov [esi+0x4],0 ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBaseClass() @ 0x0099A2D0, this class's vtable (0x01239838, named through rtti-vtables.tsv), then Data (+0x4, the counted pointer to the
//   shared state) = 0. Ego_r and FableWin both mark it as written by the programmer (compgen=0).
// Inline: the PDBs (Ego_r and FableWin) have it in tc_graphic_appearance.obj, and retail has it expanded in 0x00BD92E0, which belongs to other objects;
//   so it is an inline function of its class, from the shared header, and a pick-any COMDAT here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_CTOR_BODY_PASS26
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#include "engine/C3DAnimationBlendState.h"

// Emitter: VC7.1 puts the pick-any copy of an inline constructor into an object only where code uses it; this file-local helper is that use, nothing more (not retail's).
// It is a local object because the deleting destructor 0x004C3CD0 has the destructor expanded: VC7.1 does that only after it has expanded it once.
namespace {
void MakeOne()
{
    C3DAnimationBlendState state;
}
}
