// Grade: RELOCATION_MATCH (header ctor landed 2026-10-31; was PENDING HEADER) (retry wave 2 sec2): the retail GetSubDef<CEntitySoundDef> body (landed 0x0065F604) defined in the TU as a noinline explicit specialization lets VC7.1 keep the escaped handle's pointee in ecx for the closing `dec [ecx+4]; jne` release (was 239v230). Graded RELOCATION_MATCH with engine/CDefPointer.h's text inlined plus `CDefPointer(ENullDef) : Object(0) { }` (FableWin ??0?$CDefPointer@$$CBVCEntitySoundDef@@@@QAE@W4ENullDef@@@Z; probe 00698a30.verify.cpp); this file compiles once the header declares that ctor.
// Leaf: ?PlayCameraSoundThroughObservedThing@?A0xc2881aef@@YIXPBVCThing@@ABVCCameraManagerDef@@ABVCCharString@@@Z
// PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound) -- play a camera sound on the observed thing's sound player: the camera def's entity-sound sub-def maps the name to a sample pair (played as a sample) or else to a criteria string (played as criteria)
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// (Leaf is a prefix: the anonymous-namespace hash varies with the file path; it excludes the Call... wrapper.)
//
// Retail 0x00698A30, 230 bytes (+ int3 padding to 240), __fastcall `ret 4` (thing in ecx, def in edx, the sound name
//   on the stack).
// Callees: CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>*) const @ 0x0065F604 (landed),
//   the non-const CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inline GetTC of interface 0x10),
//   CSoundMap::GetPSoundPair @ 0x0065FBA4 (landed), CSoundInit::CSoundInit() @ 0x0041C930,
//   CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool, bool, bool) @ 0x0066B280 (landed),
//   CSoundMap::GetPCriteriaString @ 0x0069D090 (this chunk), CDefString::operator CCharString() const @ 0x00415DD0,
//   CTCSoundPlayer::PlayAttachedCriteria(const CCharString&, bool, bool, bool, long) @ 0x0066BD00 (landed),
//   ~CCharString @ 0x0099EAE0; the sub-def's virtual slot 1 (destroy) on the last release.
// Callers: nine CGameCameraManager members (0x00698B3B .. 0x00699AB0), e.g. PlayCameraSoundThroughObservedThing(const
//   CCharString&) const 0x00698B20 = `::PlayCameraSoundThroughObservedThing(ObservedThing.GetPItem(), *PDef, sound)`.
// Layout: retail CThing interface bitset +0x20 (0x10 = bit 16), interface map +0x44; Ego_r.pdb CEntitySoundDef
//   SoundMap +0x28 (CSoundMap: SoundMap +0, CriteriaMap +0x10); the def's refcount +4 behind its vptr.
// Shape: `CDefPointer<const CEntitySoundDef> soundDef;` (null, set before the thing test so the null path skips the
//   release) `if (thing && def.GetSubDef<CEntitySoundDef>(&soundDef) && thing->HasTC(0x10)) { player = GetTC(0x10); if (pair =
//   map.GetPSoundPair(sound)) player->PlayAttachedSample(*pair, CSoundInit(), true, false, false); else if (criteria =
//   map.GetPCriteriaString(sound)) player->PlayAttachedCriteria(*criteria, true, false, false, -1); }` -- the criteria's
//   CCharString temporary is homed in the dead `sound` argument slot; the CSoundInit temporary is the 0x20-byte frame
//   block.  The interface map is reached through the non-const LowerBound copy although the thing is const (modelled
//   with a const_cast in the inline GetTC).
// Name: Ego_r.pdb `?PlayCameraSoundThroughObservedThing@?A0xa59f4854@@YIXPBVCThing@@ABVCCameraManagerDef@@ABVCCharString@@@Z`.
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"

class CCameraManagerDef : public CDefClassBase { };

namespace {
void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound)
{
    CDefPointer<const CEntitySoundDef> sound_def;
    CTCSoundPlayer* player;
    if (thing && def.GetSubDef(&sound_def) && const_cast<CThing*>(thing)->GetTC(&player)) {
        const CSoundMap& map = sound_def->SoundMap;
        const CSoundPair* pair = map.GetPSoundPair(sound);
        if (pair)
            player->PlayAttachedSample(*pair, CSoundInit(), true, false, false);
        else {
            const CDefString* criteria = map.GetPCriteriaString(sound);
            if (criteria)
                player->PlayAttachedCriteria(*criteria, true, false, false, -1);
        }
    }
}
}

void __fastcall CallPlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound)
{
    PlayCameraSoundThroughObservedThing(thing, def, sound);
}
