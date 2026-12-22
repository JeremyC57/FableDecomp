// CThingCreatureBase::PlayCreatureContinuousSounds() -- when the creature def has the sound sub-def and the thing a sound component, play "SE_CREATURE_CONTINUOUS" on the next of eight round-robin "VOICE<n>" channels
// Leaf: ?PlayCreatureContinuousSounds@CThingCreatureBase@@IAEXXZ
// NF236 (2026-11-22, q12667): leaf-only self respell onto the Ego_r.pdb + FableWin.pdb spelling (access); every landed binder binds it after this hand-back.
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00665F90, 246 bytes (+10 int3), `ret`.
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x0065F604 (manifest names a propagated CAbilityDef
//   instantiation; the sub-def type is not recovered), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (the
//   inlined GetInterface for interface type 0x10 = bit 16 of the bitset word at +0x20), GFIntToCharString(long) @ 0x0099F830
//   and operator+(const char*, const CCharString&) @ 0x0099F690 (both `__fastcall`, hidden result in ecx; "VOICE"
//   @ 0x0125ABFC), the sound component's CTCSoundPlayer::SetVoiceName @ 0x0066A9D0 and CTCSoundPlayer::PlayAttachedCriteria @ 0x0066BD00
//   ("SE_CREATURE_CONTINUOUS" @ 0x0125ABE4, then 0, 0, 0, -1), CCharString(const char*, long) @ 0x0099EBF0, ~CCharString
//   @ 0x0099EAE0, the def's virtual slot 1 (+4) at a zero count.
// Globals: the round-robin voice counter 0x013BA874 (`(n + 1) % 8`, signed).
// Layout: retail CThingCreatureBase PDef +0xE0 (the landed ctor 0x00666090); CThing interface bitset +0x20, map +0x44.
// Shape: the def pointer is a CDefPointer local filled by GetSubDef, a same-TU noinline stand-in body (retail's LTCG saw it
//   keep no reference to the slot), so its inline Release at the single exit is `mov ecx,[slot] ; dec [ecx+4] ; jne`; the
//   GetSubDef result and the component test are one `&&`; the channel name is a named local built from the counter read
//   before the counter is stored back, inside its own block after the component lookup (so the lookup key, a local of
//   the inlined GetTC, shares the voice local's frame word, not the int-string temporary's).
// B_SOUNDDEF_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0065F604 is called under the home row's own name.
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
#define FABLE_RETAIL_CTCSOUNDPLAYER_VOICENAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CThingCreatureBase.h"

extern long g_CreatureContinuousSoundVoice;                              // 0x013BA874
CCharString __fastcall GFIntToCharString(long value);

void CThingCreatureBase::PlayCreatureContinuousSounds()
{
    CDefPointer<const CEntitySoundDef> def;
    CTCSoundPlayer* sound;
    if (PDef->GetSubDef(&def) && GetTC(&sound)) {
        CCharString voice = "VOICE" + GFIntToCharString(g_CreatureContinuousSoundVoice + 1);
        g_CreatureContinuousSoundVoice = (g_CreatureContinuousSoundVoice + 1) % 8;
        sound->SetVoiceName(voice);
        sound->PlayAttachedCriteria("SE_CREATURE_CONTINUOUS", false, false, false, -1);
    }
}
