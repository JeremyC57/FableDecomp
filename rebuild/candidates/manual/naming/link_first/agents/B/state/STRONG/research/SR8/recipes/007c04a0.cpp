// Leaf: ?UpdateCreatureAwarenessOfMe@CTCShotDefinitionBase@NThingShot@@MAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYUNATTACHEDSAMPLE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_None.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

void NThingShot::CTCShotDefinitionBase::UpdateCreatureAwarenessOfMe()
{
    std::vector<CThingCreatureBase*> creatures;
    const C3DVector& pos = GetParentThing().GetPos();
    long x = (long)pos.X;
    long y = (long)pos.Y;
    C2DBoxI area(x - 5, y - 5, x + 5, y + 5);
    if (PShooter.GetPItem() && !PShooter->IsDead())
        PeekThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_IsNot(*PShooter.Get()), creatures);
    else
        PeekThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_None(), creatures);
    for (std::vector<CThingCreatureBase*>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        CThingCreatureBase* creature = *it;
        if (creature && !creature->IsDead() && !MadeSound && creature->IsPlayerCharacter()) {
            CDefPointer<const CEntitySoundDef> def;
            CTCSoundPlayer* player;
            if (creature->GetTC(&player) && GetParentThing().PeekBaseDef().GetSubDef(&def)) {
                const CSoundPair* pair = def->SoundMap.GetPSoundPair("ARROW_FLY_BY");
                if (pair) {
                    player->PlayUnattachedSample(pair->FirstSound + GFRandom(pair->LastSound - pair->FirstSound, GetWorld().GetWorldSeed()), CSoundInit(), false, false);
                    MadeSound = true;
                }
            }
        }
    }
}
