// Leaf: ?UpdateCrowds@CTCVillage@@AAEXXZ
// CTCVillage::UpdateCrowds() -- when the village owner's crowd interface allows a new awe (cheer) or lynch (boo) crowd event, stamp the event frame and play the matching CROWD_CHEER / CROWD_BOO sound of the owner's entity sound def through its sound player
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006594BB, length 362 bytes (`leave`, plain `ret`): frame-pointer size TU,
//   `#pragma optimize("s", on)` below the includes (VC7.1 frames the row itself) (`push 42h ; pop ebx`).
// Callees: std::bitset<>::test 0x00410DE0; CVectorMap LowerBound const 0x004365B0 (interface 0x42) and non-const
//   0x0040F020 (interface 0x10, the sound player); CDefClassBase::GetSubDef<CEntitySoundDef> 0x0065F604; CSoundMap::
//   GetPSoundPair 0x0065FBA4; CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0; CTCEntityEvents::
//   HasEventOfTypeCreatedAfterFrame 0x00811380 (both PDBs; manifest "GetPActiveStrikeEvent" is propagated); GFGetCurrentFrame 0x0049D870;
//   CSoundInit() 0x0041C930; CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool, bool, bool)
//   0x0066B280 (as landed CTCDoor::PlaySoundW 0x00730A00); the def's slot 1 on the last release.
// Data: "CROWD_CHEER" @ 0x0125A980, "CROWD_BOO" @ 0x0125A974.
// Layout: CTCBase ParentThing +0x04; Ego_r.pdb CTCVillage LastAweCrowdEventFrame +0x20 / LastLynchCrowdEventFrame +0x24
//   (before the narrowed STLport members, unshifted); retail CThing PBaseDef +0x70 and CEntitySoundDef SoundMap +0x28
//   (as the landed CTCDoor::PlaySoundW).
// Shape: the sound def pointer is declared first (zeroed up front, null-tested release at the end, `dec [ecx+4]`); the
//   events component comes through CThing::PeekTC (const LowerBound 0x004365B0), the sound player through CThing::GetTC
//   (0x0040F020), both the shared bodies of engine/CThing.h over std::bitset<274>::test 0x00410DE0; the visible size-mode
//   GetSubDef body tells VC7.1 that &soundDef does not escape, so soundDef is loaded once, after the first name is built;
//   each name is a block-scoped named CCharString (frame order: name -8, component -0xc, key / player -0x10).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33    // GetTC calls std::bitset<274>::test itself (`lea ecx,[edi+20h]` at 0x006594F2)
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27   // PeekTC the same (0x006594D1)
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY   // the visible body, in the home's mode: this pick-any copy equals 0x0065F604
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYATTACHEDSAMPLE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPECREATEDAFTERFRAME
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY                         // std::bitset<274>::test 0x00410DE0: the visible /O2 body of the home
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER                   // 0x0040F020 / 0x004365B0: the same for the component map's LowerBound
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CTCEntityEvents.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
class CWorld {
public:
    static long FABLE_FASTCALL GetFrame();   // 0x0049D870
};
// The members of engine/CTCVillage.h that this function reads (the whole header brings in engine/CVillageDef.h).
class CTCVillage : public CTCBase { public:
    unsigned char _pad0c[0x14];
    long    LastAweCrowdEventFrame;                     // +0x20
    long    LastLynchCrowdEventFrame;                   // +0x24
    private:
    void UpdateCrowds();
    public:
};

void CTCVillage::UpdateCrowds()
{
    CDefPointer<const CEntitySoundDef> soundDef;
    const CTCEntityEvents* events;
    if (!GetParentThing().PeekTC(&events))
        return;
    CTCSoundPlayer* player;
    if (!GetParentThing().GetTC(&player))
        return;
    if (GetParentThing().PeekBaseDef().GetSubDef(&soundDef)) {
        const CSoundPair* cheer;
        {
            CCharString name("CROWD_CHEER", -1);
            cheer = soundDef->SoundMap.GetPSoundPair(name);
        }
        if (events->HasEventOfTypeCreatedAfterFrame(NEntityEvents::EVENT_VILLAGE_MOB_AWESOME_HERO, LastAweCrowdEventFrame) && cheer) {
            LastAweCrowdEventFrame = CWorld::GetFrame();
            player->PlayAttachedSample(*cheer, CSoundInit(), true, false, false);
        }
        const CSoundPair* boo;
        {
            CCharString name("CROWD_BOO", -1);
            boo = soundDef->SoundMap.GetPSoundPair(name);
        }
        if (events->HasEventOfTypeCreatedAfterFrame(NEntityEvents::EVENT_VILLAGE_MOB_LYNCHED_HERO, LastLynchCrowdEventFrame) && boo) {
            LastLynchCrowdEventFrame = CWorld::GetFrame();
            player->PlayAttachedSample(*boo, CSoundInit(), true, false, false);
        }
    }
}
