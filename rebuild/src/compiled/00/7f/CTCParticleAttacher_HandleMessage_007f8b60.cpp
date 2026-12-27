// CTCParticleAttacher::HandleMessage(const NTCMessages::CMessageBase&) -- message 5 kills the particles and attaches new ones
// Leaf: ?HandleMessage@CTCParticleAttacher@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8B60, 67 bytes, `ret 4`, slot 27 of the class table 0x0124176C.
// Callees: std::for_each 0x007F8760, vector::erase 0x004AC0F0, AttachParticles 0x007F8890. The first two are the body of DetachParticles 0x007F8860.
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
#include "engine/NTCMessages_CMessageBase.h"

void CTCParticleAttacher::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 5) {
        std::for_each(ParticleList.begin(), ParticleList.end(), CKillParticle());
        ParticleList.clear();
        AttachParticles();
    }
}
