// NThingShot::CTCShotDefinitionFireballSpell::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing) -- the base's
//   version; a creature is burnt; a living thing gets the event of a fireball hit; the sound of the spell's level is played
// Leaf: ?OnCollision@CTCShotDefinitionFireballSpell@NThingShot@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Retail: Fable.exe 0x007BDE31, 555 bytes. Slot 28 of the class table 0x01241064 (CTCShotDefinitionFireballSpell).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::OnCollision 0x007BF510, CTCBurntEffect::Reset 0x007CDD10, CCharString::CCharString 0x0099EBF0, CThing::AddTC 0x004C9D60,
//   CCharString::~CCharString 0x0099EAE0, IS_THING_ALIVE 0x0040DCE0, CHitParameters::CHitParameters 0x007A3BC0, CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CHitParameters::SetThingHitting 0x008685F0, NEntityEvents::CEventHitBySpecialAbility::CEventHitBySpecialAbility 0x00811830, CTCEntityEvents::AddEvent
//   0x008113C0, CHitParameters::~CHitParameters 0x00789358, CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00.
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30
#define FABLE_RETAIL_CTCBURNTEFFECT_RESET
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CHitParameters.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/CFireballSpellLevelDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/ThingAlive.h"
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"
#include "engine/CTCBurntEffect.h"

// CTCBurntEffect has no shared header: the two members this row needs (FableWin.pdb ?StatGetInterfaceType@CTCBurntEffect@@SI?AW4ETCInterfaceType@@XZ,
// TCI_BURNT_EFFECT 137; Ego_r ?Reset@CTCBurntEffect@@QAEXXZ).
#pragma optimize("y", off)
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionFireballSpell::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing)
{
    CTCShotDefinitionBase::OnCollision(type, position, normal, thing);
    // `test byte ptr [esi+6Ch],8` (0x007BDE55): bit 8 is in CThingCreatureBase::StatGetTypeFlags (0xF) and CThingAICreature's (0x1F),
    // not in CThingGameObject's (7) or CThingBuilding's (0x47) -- the creature type bit; no named THING_TYPE constant in the headers.
    if (thing && (thing->GetTypeFlags() & 8)) {
        CTCBurntEffect* burnt;
        if (thing->GetTC(TCI_BURNT_EFFECT, &burnt))
            burnt->Reset();
        else
            thing->AddTC("CTCBurntEffect", true, 0);
    }
    CTCEntityEvents* events;
    if (IS_THING_ALIVE(thing) && thing->GetTC(&events)) {
        CHitParameters hit;
        hit.SetThingHitting(*GetPShooter());
        events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit, HERO_ABILITY_FIREBALL_SPELL));
    }
    CDefPointer<const CFireballSpellLevelDef> def;
    long level = 0;
    if (GetShotDef().GetSubDef(&def))
        level = def->SpellLevel;
    CTCSoundPlayer* sound;
    if (ParentThing->GetTC(&sound)) {
        switch (level) {
        case 0: sound->PlayAttachedCriteria("HERO_ABILITY_FIREBALL_EXPLOSION_NO_POWERUP", true, false, false, -1); break;
        case 1: sound->PlayAttachedCriteria("HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_1", true, false, false, -1); break;
        case 2: sound->PlayAttachedCriteria("HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_2", true, false, false, -1); break;
        case 3: sound->PlayAttachedCriteria("HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_3", true, false, false, -1); break;
        }
    }
}
