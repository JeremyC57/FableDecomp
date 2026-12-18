// Leaf: ?SoberUp@CTCHeroStats@@QAEXXZ
// CTCHeroStats::SoberUp() -- cancels any pending vomit, empties the drunkenness meter and the beer reservoir, and flags the drunkenness display for an update
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A5BE, thiscall, no arguments; Ego_r.pdb / FableWin.pdb ?SoberUp@CTCHeroStats@@QAEXXZ
// (callers: CTCActionUseBed::GlobalUpdate 0x007EC710, CGameScriptInterface::SetHeroAsTeenager 0x008995D0).
// Shape: four stores in source order (FrameToVomit = -1, Drunkenness = 0, UpdateDrunkenness = true, BeerReservoir = 0) on the
// shared header's retail layout (FrameToVomit +0x1AC, Drunkenness +0x19C, UpdateDrunkenness +0x1B8, BeerReservoir +0x1A0).
// Was the free `__fastcall CTCHeroStats_SoberUp(CTCHeroStats*)` stand-in on a local padded class (kit P2_HS_2).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"

void CTCHeroStats::SoberUp()
{
    FrameToVomit = -1;
    Drunkenness = 0.0f;
    UpdateDrunkenness = true;
    BeerReservoir = 0.0f;
}
