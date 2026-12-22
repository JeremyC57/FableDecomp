// CTCDoor::PlaySoundW(const CCharString& soundName) -- play the named sound of the door's CEntitySoundDef through the owner's sound player (interface 0x10)
// Leaf: ?PlaySoundW@CTCDoor_Methods@@QAEXABVCCharString@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730A00, length 210 bytes (+ int3 padding). __fastcall, `ret 4`.
//         Ego_r.pdb: `?PlaySoundW@CTCDoor@@IAEXABVCCharString@@@Z` (protected).
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (interface 0x10, bitset word 0 bit 16),
//          CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>*) const @ 0x0065F604,
//          CSoundMap::GetPSoundPair(const CCharString&) const @ 0x0065FBA4,
//          CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool, bool, bool) @ 0x0066B280,
//          the def's virtual slot 1 (+0x04, destroy on the last release).
// Shape: the sound player is the entry select of HasTC + GetTC (component kept in esi); the out def pointer shares the
//        lookup key's frame word and is zeroed after its address is pushed; the def is read once from the out slot into a
//        holder whose destructor releases it (`dec [edi+4] ; jne`, no re-read after the calls that saw the address).
//        CSoundInit is default-constructed (1.0, 1.0, 0, 1, 1, 0, 0, -1) with GainFaderBits set to 0x8010.
// Layout: engine/CTCDoor.h (its +0x04 `m4` is CTCBase::ParentThing); retail CThing PBaseDef.Object +0x70 (PDB +0x80);
//         CEntitySoundDef::SoundMap +0x28 (PDB).
// B_SOUNDDEF_1 (2026-12-22): the row's own copy of 0x0065F604 is replaced by the shared header's body, so the object emits the pick-any copy its home row emits. The local models the notes above mention are replaced by the shared headers.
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
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR_TYPE_LAST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CTCDoor.h"

struct CTCDoor_Methods : CTCDoor {
    void PlaySoundW(const CCharString& soundName);
};

void CTCDoor_Methods::PlaySoundW(const CCharString& soundName)
{
    CTCSoundPlayer* player;
    if (GetParentThing().GetTC(&player)) {
        CDefPointer<const CEntitySoundDef> sound_def;
        if (GetParentThing().PeekBaseDef().GetSubDef(&sound_def)) {
            const CSoundPair* pair = sound_def->SoundMap.GetPSoundPair(soundName);
            if (pair) {
                CSoundInit init;
                init.GainFaderBits = 0x8010;
                player->PlayAttachedSample(*pair, init, true, false, false);
            }
        }
    }
}
