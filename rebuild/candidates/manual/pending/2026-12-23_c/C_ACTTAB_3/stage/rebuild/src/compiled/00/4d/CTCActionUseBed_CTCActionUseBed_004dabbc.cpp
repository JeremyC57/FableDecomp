// CTCActionUseBed::CTCActionUseBed(CThing&) (0x004DABBC) -- CTCActionUseBase(owner), own class table, idle bed state, usable by the hero, two empty thing pointers
// Leaf: ??0CTCActionUseBed@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DABBC, 75 bytes, compiled for size. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CTCActionUseBase::CTCActionUseBase(CThing&) 0x004DA939, CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) 0x004A96F0 (twice, with a null
//   thing). Own class table 0x0123F784; the destructor is 0x007EBDD0, the scalar deleting destructor 0x004DAC1A.
// Layout: engine/CTCActionUseBed.h (Ego_r.pdb, 0x34 bytes, byte-packed): PBuilding +0x23 and PThingUser +0x2b are unaligned.
// Shape: the constructor is written in the class (FABLE_RETAIL_CTCACTIONUSEBED_INLINE_CTOR), so VC7.1 writes it as a pick-any copy with the class table and the
//   scalar deleting destructor.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_BED_USE_PASS28
#define FABLE_RETAIL_VT_CTCACTIONUSEBED
#define FABLE_RETAIL_CTCACTIONUSEBED_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CTCActionUseBed.h"
namespace {
// Fidelity: scaffolding, not retail (never called): makes the unit write the constructor.
CTCActionUseBed* MakeBed(CThing& thing) { return new CTCActionUseBed(thing); }
}
