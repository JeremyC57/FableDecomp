// NCreatureMode::CModeSummonerSummon::CModeSummonerSummon(CThing&, CThing&) -- CModeStandBase(thing), the "SUMMON" group filter, PTarget = &target,
//   empty CreatePositions, Timer / NumCreated 0
// Leaf: ??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC0B0, 173 bytes (`ret 8`). Vtable 0x01282BA0 (NCreatureMode::CModeSummonerSummon). PDB spelling
//   Ego_r 0x00903890 + FableWin 0x029F0A90 (references; the landed self was the pointer form ...@@QAE@PAVCThing@@0@Z).
// Callees: CModeStandBase::CModeStandBase(CThing&) 0x00861E00; CCharString(const char*, long = -1) 0x0099EBF0 ("SUMMON" @ 0x01282BD0),
//   CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CCRC 0x004014A0 (the inline CAnimFilterOfGroup ctor);
//   CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / SetPItem 0x00A01B90 (CIntelligentPointer<CThing>(CThing*)).
// Agent BEH42 (2026-12-07, run uMS): port + respell onto the new shared header engine/NCreatureMode_CModeSummonerSummon.h (the
//   ScreamerSuperAttack 0x008AC3F0 recipe: full CModeBase vtable, CModeStandBase, inline CAnimFilterOfGroup ctor); was the row-local
//   CCharString / CCRC / CAnimFilterOfGroup / CIntelligentPointer / STLport vector / CModeStandBase models and the pointer-form self. The emitted
//   ??_7 binds every slot as retail 0x01282BA0 (slots 5 / 6 respelt in this run: 0x008D68E0 / 0x008D6900; slot 0 ??_G bytes EQ with 0x008CC310).
// Shape: the filter is built from an implicit CCharString conversion temporary of the literal; the target through the CIntelligentPointer<CThing>
//   (CThing*) ctor; the vector's three words and the two longs are five zero stores from the register the CRC test zeroed.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerSummon.h"

namespace NCreatureMode {
CModeSummonerSummon::CModeSummonerSummon(CThing& thing, CThing& target)
    : CModeStandBase(thing)
    , Filter("SUMMON")                         // literal @ 0x01282BD0 (masked)
    , PTarget(&target)
    , Timer(0)
    , NumCreated(0)
{
}
}
