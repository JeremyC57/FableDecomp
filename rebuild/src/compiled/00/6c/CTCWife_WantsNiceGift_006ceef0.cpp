// CTCWife::WantsNiceGift()
// Leaf: ?WantsNiceGift@CTCWife@@QAE_NXZ
// Agent BEH6 (2026-12-06, run wife; NAME_FIXES_QUEUE PRIORITY beh5, T3_PORT_QUEUE nf378): ported onto engine/CTCWife.h (FABLE_RETAIL_CTCWIFE +
//   the add-only FABLE_RETAIL_CTCWIFE_NOTICEQUERIES opt-in, which declares the public query): the self is the Ego_r.pdb (0x00703DB0) +
//   FableWin.pdb (0x0248D840) spelling ?WantsNiceGift@CTCWife@@QAE_NXZ. Were the row-local stand-ins CTCWife_Retail (self
//   ?WantsNiceGift@CTCWife_Retail@@QAE_NXZ) and CHeroMarriageDefCalls; the def is now engine/CHeroMarriageDef.h (retail branch), the frame
//   counter engine/CWorld.h, the frame rate engine/CMainGameComponent.h.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CEEF0, oracle length 44 bytes.
// Retail CTCWife: +0x0C PHeroMarriageDef (CDefPointer object), +0x84 FrameLastReceivedNiceGift (Ego_r +0x88: the retail STLport map before
//   it is 4 bytes smaller). CHeroMarriageDef +0x48 = SecondsBetweenReceivingGiftOpinionReactionCanHappen. A wife wants another nice gift once
//   more frames than that many seconds (at the frame rate) have passed since the last one.
// Lane feedback: the frame-rate global must be read into a local before the call (retail holds it in ebx), and declared AFTER the def
//   local, or the callee-saved registers swap. RELOCATION_MATCH.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCWIFE_NOTICEQUERIES
#define FABLE_RETAIL_CWORLD
#include "engine/CTCWife.h"
#include "engine/CHeroMarriageDef.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

bool CTCWife::WantsNiceGift()
{
    const CHeroMarriageDef* def = PHeroMarriageDef.Get();
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    return CWorld::GetFrame() - FrameLastReceivedNiceGift >
           def->SecondsBetweenReceivingGiftOpinionReactionCanHappen * framesPerSecond;
}
