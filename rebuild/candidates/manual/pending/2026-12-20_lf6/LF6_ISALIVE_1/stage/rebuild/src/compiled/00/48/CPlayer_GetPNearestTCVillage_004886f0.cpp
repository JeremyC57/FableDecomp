// CPlayer::GetPNearestTCVillage -- nearest village component for the living player character.
// Retail: 0x004886F0, 196 bytes; thiscall.
// Grade: VERIFIED_MATCH; see ROW.json and PROBES.md for verification or remaining residue.
// Leaf: ?GetPNearestTCVillage@CPlayer@@QBEPBVCTCVillage@@XZ
// Flags: none
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
// Link-first group 2 (LF6): CThing::IsIncludedInThingScans as retail spells it (`mov cl,al ; not cl ; test cl,1`, out-of-line copy 0x0048BC40),
// so this TU's pick-any copies of it and of the CThingSearchTools scan template it calls equal the retail homes. Leaf unchanged.
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGVILLAGE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_NEARESTVILLAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingVillage.h"
#include "engine/CTCVillage.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/ThingAlive.h"
#include "stlport/member_binders.h"
const CTCVillage* CPlayer::GetPNearestTCVillage() const
{
    if(IS_THING_ALIVE(PeekPPlayerCharacter())){
        const CThingVillage* pvillage=0;
        if(GetThingSearchTools().GetPBestLeafThing(std::bind2nd(std::mem_fun_ref(&CThing::HasTC),TCI_VILLAGE),
            CThingCompare_Nearest(GetPPlayerCharacter()->PeekPos()),&pvillage)){
            const CTCVillage* ptcvillage;
            pvillage->PeekTC(&ptcvillage);
            return ptcvillage;
        }
    }
    return 0;
}