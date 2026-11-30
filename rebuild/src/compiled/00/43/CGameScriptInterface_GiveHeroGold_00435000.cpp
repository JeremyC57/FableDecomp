// CDisplayEngine::RenderHeroFuckShit(const CInterpolationInfo&) const -- when the main player's creature is alive and has its region
//   display component (interface type 0x8e), let it draw (CTCRegionDisplay::GlobalDraw)
// Leaf: ?RenderHeroFuckShit@CDisplayEngine@@IBEXABVCInterpolationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00435000, length 98 bytes (+ int3 padding). `ret 4`.
// Callees: CPlayerManager::GetMainPlayer const @ 0x00449960 (`GetPlayer([ecx+1Ch])`), CPlayer::PeekPControlledCreature @ 0x00487DD0,
//   CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (the inlined PeekTC for type 0x8e = bit 14 of the bitset word at
//   +0x30, `test ch,40h`), CTCRegionDisplay::GlobalDraw @ 0x00639E40.
// Shape: the hero is a local (the alive idiom on a register), then the out-parameter PeekTC template as the condition (its out
//   pointer shares the key's frame word); the argument is re-read from its slot after the lookup.
// NF552 (2026-11-30; F548-1 item 1, PLAN2 P5a class move, NF524 port_onto_header / R522-7): was ?GiveHeroGold@CGameScriptInterface@@QAEXJ@Z
//   (a row-local CGameScriptInterface view with PlayerManager at +0x0C and a made-up CTCHeroMoney::GiveGold callee). +0x0C is
//   CDisplayEngine's PlayerManager (engine/CDisplayEngine.h, asserted), the only caller is CDisplayEngine::DoRender 0x00435530 (this = the
//   display engine), and the table binds this address to the Ego_r.pdb / FableWin.pdb ?RenderHeroFuckShit@CDisplayEngine@@IBEXABVCInterpolationInfo@@@Z
//   from that landed caller; engine/CDisplayEngine.h declares it (_DORENDER_BODY: protected const, Ego_r donor order 0x00446F40 /
//   0x00446FC0 = retail 0x00435000 / 0x00435070, the landed sibling RenderHeroDrunkenness). Interface 0x8e is TCI_REGION_DISPLAY and its
//   call 0x00639E40 is the landed ?GlobalDraw@CTCRegionDisplay@@QBEXABVCInterpolationInfo@@@Z (engine/CTCRegionDisplay.h, REGION_DRAW_PASS29),
//   which takes the same CInterpolationInfo the caller passed (was bound as ?GiveGold@CTCHeroMoney@@QBEXJ@Z, in no PDB set).
class CTCBase;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CTCREGIONDISPLAY
#define FABLE_RETAIL_REGION_DRAW_PASS29
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C2DBoxF.h"
#include "engine/CDisplayEngine.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
class CThingPlayerCreature : public CThing { };   // HEAD's row-local completion (engine/CThingPlayerCreature.h needs the retail CThing chain, which changes the PeekTC shape)
#include "engine/CTCRegionDisplay.h"

void CDisplayEngine::RenderHeroFuckShit(const CInterpolationInfo& info) const
{
    const CPlayerManager& players = *PlayerManager;   // the const GetMainPlayer 0x00449960, as retail calls it
    const CThing* hero = players.GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead()) {
        const CTCRegionDisplay* display;
        if (hero->PeekTC(TCI_REGION_DISPLAY, &display))
            display->GlobalDraw(info);
    }
}
