// NCreatureAI::Talk(CThingAICreature& creature, CThingCreatureBase& listener, const CCharString& sound_name, bool, bool tell_listener) -- play the creature's entity-sound for the name at the listener: needs the creature's sound player and entity-sound def and the listener's event component; with tell_listener, skip it while the listener already holds a type-0x12 event and post a CEventHeroHasBeenSpokenToByVillagers after playing
// Leaf: ?Talk@NCreatureAI@@YIXAAVCThingAICreature@@AAVCThingCreatureBase@@ABVCCharString@@_N3@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008643A0, 320 bytes incl. int3 padding, /Gr `__fastcall` (creature in ecx,
//   listener in edx, the name, an unused bool and tell_listener on the stack), `ret 0Ch`.
// Identity: the catalog's "Talk" (_global) is the PDB name set's
//   `?Talk@NCreatureAI@@YIXAAVCThingAICreature@@AAVCThingCreatureBase@@ABVCCharString@@_N3@Z`; the first bool is never
//   read in retail.
// Callees: CCharString copy ctor 0x0099EC30 / dtor 0x0099EAE0, CVectorMap::LowerBound 0x0040F020 (non-const),
//   CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>*) const 0x0065F604 (a same-TU noinline
//   stand-in, the GetSubDef<T> body of the landed AddWound 0x00757B30: external, the release reloads the def pointer
//   for the Destroy call), CSoundMap::GetPSoundPair(const CCharString&) const
//   0x0065FBA4, CTCEntityEvents::HasEventOfType(EEventType) const 0x00811340 (catalog "CPlayer::HasMode" is propagated),
//   CSoundInit::CSoundInit() 0x0041C930, CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool,
//   bool, bool) 0x0066B280, operator new 0x00BFEA1A, CTCEntityEvents::AddEvent(CEventBase*) 0x008113C0.
// Layout: CThing UsingComponents +0x20, Components +0x44, PBaseDef +0x70; CEntitySoundDef SoundMap +0x28 (Ego_r);
//   CSoundInit 32 bytes; NEntityEvents::CEventBase {vptr, long WorldFrame +4} (8 bytes); the event's vtable 0x01276E00
//   (RTTI NEntityEvents::CEventHeroHasBeenSpokenToByVillagers). TC interface types: 0x10 CTCSoundPlayer, 0x42
//   CTCEntityEvents.
// Shape: the name is copied into a local CCharString first, then the function-scope entity-sound CDefPointer (its
//   zero store lands between the HasTC(0x10) test and its branch, its storage the dead name-reference argument slot;
//   the release is skipped on the path that never called GetSubDef); the sound player and the listener's event
//   component through the direct-return non-const GetTC; the bool args to PlayAttachedSample are pushed before the CSoundInit temporary is constructed.
// B_SOUNDDEF_1 (2026-12-22): the row's own copy of 0x0065F604 is replaced by the shared header's body, so the object emits the pick-any copy its home row emits.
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
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYATTACHEDSAMPLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CThingAICreature.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHeroHasBeenSpokenToByVillagers.h"

namespace NCreatureAI {
void __fastcall Talk(CThingAICreature& creature, CThingCreatureBase& listener, const CCharString& sound_name, bool, bool tell_listener)
{
    CCharString name(sound_name);
    CDefPointer<const CEntitySoundDef> sound_def;
    CTCSoundPlayer* sound_player;
    CTCEntityEvents* events;
    if (creature.GetTC(&sound_player) && creature.PeekBaseDef().GetSubDef(&sound_def) && listener.GetTC(&events)) {
        if (!tell_listener || !events->HasEventOfType(NEntityEvents::EVENT_HERO_HAS_BEEN_SPOKEN_TO_BY_VILLAGERS)) {
            const CSoundPair* pair = sound_def->SoundMap.GetPSoundPair(name);
            if (pair) {
                sound_player->PlayAttachedSample(*pair, CSoundInit(), true, false, false);
                if (tell_listener)
                    events->AddEvent(new NEntityEvents::CEventHeroHasBeenSpokenToByVillagers);
            }
        }
    }
}
}
