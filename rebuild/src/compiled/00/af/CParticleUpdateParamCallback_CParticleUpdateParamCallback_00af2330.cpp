// NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>::CParticleUpdateParamCallback() -- base CBaseClassNonCopyable(), then this class's vtable
// Leaf: ??0?$CParticleUpdateParamCallback@KK@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF2330, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],offset CParticleUpdateParamCallback::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2F0 runs, then the compiler stores this class's vtable (0x0129F3E4
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Name: FableWin.pdb; the type descriptor of the class table 0x0129F3E4 is .?AV?$CParticleUpdateParamCallback@KK@NParticleEngine@@.
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_CTOR
#include "engine/CPSCBase.h"

namespace NParticleEngine {
template <class K, class V> CParticleUpdateParamCallback<K, V>::CParticleUpdateParamCallback() : CBaseClassNonCopyable()
{
}
template CParticleUpdateParamCallback<unsigned long, unsigned long>::CParticleUpdateParamCallback();
}
