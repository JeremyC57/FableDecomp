// CTCTavernGame::OnInitialActivate() -- reset the game state, drop the game master and load the three fonts the tavern-game def names
// Leaf: ?OnInitialActivate@CTCTavernGame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EA650, 654 bytes, plain `ret`. Vtable 0x012560BC slot 6; Ego_r.pdb / FableWin.pdb
//   ?OnInitialActivate@CTCTavernGame@@UAEXXZ. The derived games call it non-virtually (landed CTCTavernGameCardBase 0x008F1250,
//   CTCTavernGameSpotTheAddition 0x007D83C0).
// Callees: CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10 (the
//   CIntelligentPointer<CThingAICreature> temporary, vptr 0x0123E7E0), CDefClassBase::GetSubDef<CTavernGameDef> 0x005ED4A0 (through
//   the inline GetDef), CDefStringTable::GetString 0x009D49B0 on GDefStringTable 0x013CA828 (the inline CDefString conversion),
//   CFontManager::GetFont 0x009E2C80 on PFontManager 0x013B838C, ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC (the
//   count blocks of the inline CCountedPointer<CFontBank> assignments / temporaries); the def's release (slot 1).
// Shape: one full expression per font (`PScoreFont = PFontManager->GetFont(def->ScoreFont);`): the CCharString temporary lives
//   until after the counted-pointer temporary's release; the def's release has no null test (the def was dereferenced).
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, C32W form, 2026-12-11): the row defined GetSubDef<CTavernGameDef> as a strong
//   explicit specialization (COMDAT selection 1), so the includers that emit the shared header body as a pick-any COMDAT (landed
//   0x007D2FF0 CoinGolf FrameUpdate, Codex pass 32 row 0x007D00F0 ShoveHaPenny FrameUpdate, the owner 0x005ED4A0) gave LNK2005 in the
//   full-definer link. The same body now comes from engine/CDefClassBase_GetSubDef.h at the same point of the TU (still visible, still
//   out of line), and the object emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88). Was: a same-TU strong
//   `template <>` definition.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // 0x004D6931 as in Fable.exe
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
// GetSubDef<CTavernGameDef> 0x005ED4A0 (landed, same body, now from the shared header; the landed FrameUpdate 0x005EB9E0 defines it the same way): retail's TU
// holds it, so VC7.1 sees the def slot is not captured -- the def stays known non-null after `def->ScoreFont` and its release has
// no null test (0x005EA8B8..0x005EA8D7).
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CThingAICreature.h"
#include "engine/CFontManager.h"

void CTCTavernGame::OnInitialActivate()
{
    IsBeingPlayed = false;
    TavernGameState = ETGS_NONE;
    PGameMaster = CIntelligentPointer<CThingAICreature>(0);
    GameInSession = false;
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    BaseBet = 0;
    PScoreFont = PFontManager->GetFont(def->ScoreFont);
    PTargetFont = PFontManager->GetFont(def->TargetFont);
    PStatsFont = PFontManager->GetFont(def->StatsFont);
    HasPrizeBeenGiven = false;
    Draw = false;
}