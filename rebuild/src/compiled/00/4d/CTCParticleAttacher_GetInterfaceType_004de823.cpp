// CTCParticleAttacher::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCParticleAttacher@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE823, 6 bytes, slot 21 of the class table 0x0124176C.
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

ETCInterfaceType CTCParticleAttacher::GetInterfaceType() const
{
    return TCI_PARTICLE_ATTACHER;
}
