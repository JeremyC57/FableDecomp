// CTCNymph::GetShouldSummon() -- ready to summon, and the summon component of the thing has creatures left
// Leaf: ?GetShouldSummon@CTCNymph@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080FD30, 85 bytes. CThing::GetTC is expanded.
// Callees: the component map's LowerBound 0x0040F020, CTCAISummon::GetNumberCanSummon 0x007FDF60.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_LIFETIME
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCNymph.h"
#include "engine/CTCAISummon.h"

bool CTCNymph::GetShouldSummon()
{
    if (ReadyToSummon) {
        CTCAISummon* summon;
        if (ParentThing->GetTC(TCI_AI_SUMMON, &summon))
            return summon->GetNumberCanSummon() > 0;
    }
    return false;
}
