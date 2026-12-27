// CTCParticleAttacher::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCParticleAttacher@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0BBD, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004DE7FD.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCParticleAttacher.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCParticleAttacher::Alloc(CThing& thing)
{
    return new CTCParticleAttacher(thing);
}
