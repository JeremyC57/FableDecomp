// CTCParticleAttacher::DetachParticles() -- kills the particles and empties the list
// Leaf: ?DetachParticles@CTCParticleAttacher@@QAEXXZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8860, 47 bytes. Calls at 0x00641474, 0x00773576, 0x007DE6AE, 0x007DF01B and 0x008CD010.
// Callees: std::for_each 0x007F8760, vector::erase 0x004AC0F0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // clear() calls 0x004AC0F0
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
#include "engine/CKillParticle.h"
#include "stlport/fable_algorithm.h"

void CTCParticleAttacher::DetachParticles()
{
    std::for_each(ParticleList.begin(), ParticleList.end(), CKillParticle());
    ParticleList.clear();
}
