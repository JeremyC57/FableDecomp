// NScript::CV_DemonDoorsScript::CDF_ThreeSuits::DressedAsBandit() -- true when the hero wears all five Bandit Camp clothing items (shirt,
// trousers, hat, boots, gloves), checked in that order with short-circuit.
// Leaf: ?DressedAsBandit@CDF_ThreeSuits@CV_DemonDoorsScript@NScript@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E72F00, length 416 bytes (0x192 code + int3 pad).
// Identity: Ego_r.pdb / FableWin.pdb ?DressedAsBandit@CDF_ThreeSuits@CV_DemonDoorsScript@NScript@@AAE_NXZ; engine/CV_DemonDoorsScript.h
//   (FABLE_RETAIL_CDF_THREESUITS) declares it at 0x00E72F00 and the landed caller CDF_ThreeSuits::Main 0x00E72630 binds it. Was the local
//   CDF_ThreeSuits model spelling ?DressedAsBandit@CDF_ThreeSuits@@QAE_NXZ (NF554, 2026-11-30: ported onto the header with the landed
//   caller 0x00E72630's preamble).
// Callees: 0x0099EBF0 CCharString(const char*, long) (x5), CGameScriptInterfaceBase (Game, +4) slot 70 (+0x118) GetHero, slot 187
//   (+0x2ec) IsWearingClothingItem(const CScriptThing&, const CCharString&) const, 0x0099EAE0 ~CCharString (x5, each under its flag).
// Shape: one `&&` chain of five implicit-literal CCharString temporaries: without C++ exceptions VC7.1 tracks the constructed temporaries
//   in ebx (1, 3, 7, 0xf, 0x1f), parks the bool in a frame byte and destroys them in reverse.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDF_THREESUITS
#include "engine/CV_DemonDoorsScript.h"
#include "engine/CGameScriptInterfaceBase.h"

bool NScript::CV_DemonDoorsScript::CDF_ThreeSuits::DressedAsBandit()
{
    return Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_SHIRT_BANDITCAMP")
        && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_TROUSERS_BANDITCAMP")
        && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_HAT_BANDITCAMP")
        && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_BOOTS_BANDITCAMP")
        && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_GLOVES_BANDITCAMP");
}
