// CTCParticleAttacher::OnInitialActivate() -- attaches the particles when there are none yet
// Leaf: ?OnInitialActivate@CTCParticleAttacher@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8B50, 14 bytes, slot 6 of the class table 0x0124176C. It ends with a jump to AttachParticles 0x007F8890.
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

void CTCParticleAttacher::OnInitialActivate()
{
    if (ParticleList.empty())
        AttachParticles();
}
