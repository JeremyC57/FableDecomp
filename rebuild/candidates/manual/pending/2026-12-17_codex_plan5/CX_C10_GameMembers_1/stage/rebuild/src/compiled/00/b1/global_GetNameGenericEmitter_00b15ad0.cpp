// Leaf: ?GetGUIName@CPSCEmitterGeneric@NParticleEngine@@UBE?AVCCharString@@XZ
// _global::GetName_GenericEmitter() -- returns "Generic Emitter" as a CCharString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B15AD0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "Generic Emitter" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused. Naming: the literal is not a class name (an action/event token), so the body is landed as a free-standing
// name getter; the manifest's `CActionDoCreatureAction::GetActionName` is the propagated family label.
#define FABLE_RETAIL_CPSCEMITTERGENERIC_CTOR
#define FABLE_RETAIL_CPSCEMITTERGENERIC_ALLOC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCARDINALSPLINE_APPENDCONTROLPOINT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCardinalSpline.h"
#include "engine/CPSCEmitterGeneric.h"
#include "engine/GFDebugPDynamicCast.h"


class CCharString NParticleEngine::CPSCEmitterGeneric::GetGUIName() const
{
    return CCharString("Generic Emitter", -1);
}
