// CTCWife::IsOfferingSex() const -- the wife offers sex once she has been in love with her husband at home for longer than the def's delay
// Leaf: ?IsOfferingSex@CTCWife@@QBE_NXZ
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7): was ?IsOfferingSex@CTCWife_Sex@@QBE_NXZ (a row-local carrier over a
//   renaming-include CTCWifeLayout view with row-local CTCBase / CWorld / CMainGameComponent models); now the member of the retail
//   branch of engine/CTCWife.h (FABLE_RETAIL_CTCWIFE, the preamble of the landed 0x006D03E0; the typed PHeroMarriageDef +0x0C),
//   CTCBase::GetWorld from engine/CTCBase.h and the inline CWorld::GetFramesPerSecond of engine/CWorld.h
//   (FABLE_RETAIL_CWORLD_GETFRAMESPERSECOND, the landed 0x00970F30 opt-in). Ego_r.pdb / FableWin.pdb ?IsOfferingSex@CTCWife@@QBE_NXZ.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CEEA0, length 76 bytes (+ int3 padding).
// Callees: CTCBase::GetWorld() @ 0x00686A70 (returns g->+0x24; byte-identical twin of 0x00686A80; manifest
// "CViewBase::GetDisplayEngine" is propagated) -- its result only reaches the static frames-per-second getter, so the
// call stays and nothing reads eax; CWorld::GetFrame() @ 0x0049D870 (manifest "GFGetPreMainMemoryUsed", propagated).
// Global 0x01375550 = frames per second (long, 15).
// Ego_r.pdb: ?IsOfferingSex@CTCWife@@QBE_NXZ. Layout: engine/CTCWife.h (PHeroMarriageDef +0x0c,
// FrameEnteredLoveWithHusbandPresentAtHome +0x60); engine/CHeroMarriageDef.h SecsInLoveAndHusbandPresentBeforeSexOffered
// +0xb0.
// Shape: the frames-per-second value is a long local (homed for `fild`) read before the frame call, the def pointer a
// local taken before the call too (kept in edi across it), the elapsed frames another long local; `elapsed > fps * secs` compares with `fcompp ; test ah,5 ; jp`, the bool result materialised with full-register
// `mov eax,1` / `xor eax,eax` tails.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GETFRAMESPERSECOND
#include "engine/CTCWife.h"
#include "engine/CHeroMarriageDef.h"
#include "engine/CWorld.h"

bool CTCWife::IsOfferingSex() const
{
    long framesPerSecond = GetWorld().GetFramesPerSecond();
    const CHeroMarriageDef* def = PHeroMarriageDef.Get();
    long framesInLove = CWorld::GetFrame() - FrameEnteredLoveWithHusbandPresentAtHome;
    return framesInLove > framesPerSecond * def->SecsInLoveAndHusbandPresentBeforeSexOffered;
}
