#include "fable_compiler.h"
// NPlayerGui::CDrawGuildSeal::Update() -- track the hero's ready-to-level-up state (an adult hero with an experience component; a rising edge queues the guild-seal message) and, once the current message has run out, show the next queued message unless the GUI or the display blocks it
// Leaf: ?Update@CDrawGuildSeal@NPlayerGui@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() called (0x00410DE0); bitset pad _pad1[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065196C, length 274 bytes (frame pointer, `push ecx` frame).
// Callees: CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::PeekPControlledCreature @ 0x00487DD0, IS_THING_ALIVE @ 0x0043DBF0
// (`__fastcall`, the instantiation next to the CThing* one), CThingCreatureBase::IsChild @ 0x00661F70, std::bitset::test @ 0x00410DE0,
// the interface map LowerBound const @ 0x004365B0, CTCHeroExperience::IsReadyToLevelUp @ 0x006D7CB0, PeekGuiDef @ 0x00438570
// (`__fastcall`), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CDrawGuildSeal::AddMessage(const
// CCharString&, long, bool) @ 0x0064E0DA, CWorld::GetFrame @ 0x0049D870, CDrawGuildSeal::DisplayNextMessage @ 0x0064A9C8; the
// game script interface's virtual slot 395 (+0x62c, IsInMovieSequence). "" @ 0x0122D70E.
// Layout: PDB CDrawBase/CDrawGuildSeal with the retail 12-byte vector (as the landed SetEnabled 0x00643F7C): PlayerGui +4,
// PlayerManager +8, World +0xc, Component +0x10, ReadyToLevelUp +0x29, CurrentMessageEndFrame +0x60, Messages (STLport deque:
// start iterator +0x68, finish +0x78); all classes from the engine headers (CWorld's two flags +0xd5/+0xd6, CSubtitleRenderer::InCutscene
// inside CPlayerGui +0xf6, CPlayerGuiDef::DPadGuildSealLevelUpGraphic +0x1bc).
// Shape: frame-pointer size TU; every failing test of the level-up block falls to one `ReadyToLevelUp = false` (goto past it on
// success); IS_THING_ALIVE binds a converted base-pointer temporary in the frame slot, which the interface key then reuses; the
// message text is a named CCharString local built before the argument pushes; the component lookup is CThing::PeekTC.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/CVectorMap.h"      // first: the called LowerBound 0x004365B0 is compiled as its owner is (/O2), not with this file's size flags
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_HP16_DECLS
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_REGIONLOAD_ACCESSORS
#define FABLE_RETAIL_CWORLD_EXPERIENCESPENDINGENABLED
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISCHILD
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_ISREADYTOLEVELUP
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CInterpolationInfo.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/NPlayerGui_CDrawGuildSeal.h"

namespace NPlayerGui {
void CDrawGuildSeal::Update()
{
    if (World.IsExperienceSpendingEnabled() && World.IsTeleportingEnabled()) {
        const CThingPlayerCreature* hero = PlayerManager.GetMainPlayer().PeekPControlledCreature();
        const CTCHeroExperience* experience;
        if (IS_THING_ALIVE(hero) && !hero->IsChild() && hero->PeekTC(TCI_HERO_EXPERIENCE, &experience) && experience) {
            bool ready = experience->IsReadyToLevelUp();
            if (ready != ReadyToLevelUp) {
                ReadyToLevelUp = ready;
                if (ready) {
                    const CPlayerGuiDef& def = CPlayerGui::PeekGuiDef();
                    CCharString text("");
                    AddMessage(text, def.DPadGuildSealLevelUpGraphic, false);
                }
            }
            goto messages;
        }
    }
    ReadyToLevelUp = false;
messages:
    if (CWorld::GetFrame() > CurrentMessageEndFrame && !PlayerGui.GetSubtitleRenderer().IsInCutscene() &&
        !Component.PeekWorld().GetGameScriptInterface().IsInMovieSequence() && !Messages.empty())
        DisplayNextMessage();
}
}
#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
