// CTCParticleAttacher::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCParticleAttacher@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE829, 16 bytes, `ret 4`, slot 22 of the class table 0x0124176C. Callee: StatGetClassTypeName 0x004D4A43.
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

CCharString CTCParticleAttacher::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
