// CTCTavernGameCardBlackjack::Alloc(CThing& thing) -- the registry factory: a new CTCTavernGameCardBlackjack for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCTavernGameCardBlackjack@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCTavernGameCardBlackjack.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5AAA, 32 bytes: operator new(0x378) 0x00BFEA1A, null-checked, then the constructor 0x007DB280.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_BLACKJACK_DEAL_PASS23
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_ALLOC
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCTavernGameCardBlackjack.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCTavernGameCardBlackjack::Alloc(CThing& thing)
{
    return new CTCTavernGameCardBlackjack(thing);
}
