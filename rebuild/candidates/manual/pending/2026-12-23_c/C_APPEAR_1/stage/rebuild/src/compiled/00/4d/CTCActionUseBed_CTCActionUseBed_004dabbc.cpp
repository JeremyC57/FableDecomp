// CTCActionUseBed::CTCActionUseBed(CThing& thing) -- a bed that nobody uses, which the hero may use
// Leaf: ??0CTCActionUseBed@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DABBC, 75 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCActionUseBase::CTCActionUseBase 0x004DA939, CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) 0x004A96F0.
// Class table: 0x0123F784.
// Compiled for size.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_BED_USE_PASS28
#define FABLE_RETAIL_VT_CTCACTIONUSEBED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCActionUseBed.h"

#pragma optimize("s", on)
CTCActionUseBed::CTCActionUseBed(CThing& thing)
    : CTCActionUseBase(thing), WaitingForFadeOut(false), WaitingForFadeIn(false), InAtomicAction(false), WaitingForConfirmation(false), PlayerNumberOfThingUsingBed(-1), Cost(0),
      UseableByHero(true), OwnedByHero(false), ForceTrespassOnceFadedOut(false), PBuilding(0), PThingUser(0)
{
}
