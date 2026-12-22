// CTCShotDefinitionBase::UpdateCreatureAwarenessOfMe() -- gather the things in the 10x10 square around the shot (excluding the living shooter); the first living creature that can hear it and has the AI TC plays a random ARROW_FLY_BY sound from the shot's sound def, and the shot remembers it made its sound
// Leaf: ?UpdateCreatureAwarenessOfMe@CTCShotDefinitionBase@NThingShot@@MAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x007C04A0, 496 bytes (plain `ret`).
// Callees: CThing::GetPos 0x004C73D0, __ftol2 0x00BFEA70, CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CTCBase::GetThingSearchTools 0x00686D90, CThingSearchTools::GetAllThingsInRoughArea<IsNot> 0x00725F10 / <all> 0x007197C0,
//   LowerBound 0x0040F020, CDefClassBase::GetSubDef 0x0065F604, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0,
//   sound-group lookup 0x0065FBA4, CSoundInit() 0x0041C930, CTCBase::GetWorld 0x00686A70, CWorld::GetWorldSeed 0x0049D810,
//   GFRandom 0x004CDAE0 (__fastcall), CTCAI::PlaySound 0x0066ACE0, free 0x00BFEA14.
// Layout: Ego_r.pdb CTCShotDefinitionBase minus 4 after the 12-byte HitThingsList vector: PShooter +0x28, MadeSound +0x65.
//   CThing: TC bitset +0x20 (bit 0x10 = +0x20 bit 16), interface map +0x44, Dead +0x91 bit 0, def class +0x70.
// Shape: the empty filter has a user ctor (no zero store); the sound def is declared before the AI-TC GetInterface (its
//   zero store sits between the bit test and the jump); GetSubDef has a same-TU stand-in so the def stays in edi; the
//   sound name is a named CCharString in its own block (lea, not the ctor's eax); the def class comes from an inline
//   owner accessor (edx/ecx/eax order at the GetSubDef call).
// B_SOUNDDEF_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0065F604, 0x0066ACE0 and 0x007197C0 are called under the home rows' own names. The class is NThingShot::CTCShotDefinitionBase and the function is virtual.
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
