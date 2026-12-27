// CTCParticleAttacher::CTCParticleAttacher(CThing&) -- the component of a thing: no particles yet
// Leaf: ??0CTCParticleAttacher@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE7FD, 38 bytes, `ret 4`, compiled for size. Class table: 0x0124176C (RTTI .?AVCTCParticleAttacher@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // called: 0x004406D0
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCParticleAttacher.h"

CTCParticleAttacher::CTCParticleAttacher(CThing& thing)
    : CTCBase(thing)
{
}
