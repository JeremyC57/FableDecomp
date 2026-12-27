// CTCActionUseBed::~CTCActionUseBed() (0x007EBDD0) -- leave the global update list, drop both thing pointers, release the action-use definition, then ~CTCBase
// Leaf: ??1CTCActionUseBed@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EBDD0, 62 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThingUser +0x2b, then PBuilding +0x23),
//   slot 1 of the definition when its count drops to zero, CTCBase::~CTCBase 0x00686830 (tail jump). Own class table 0x0123F784; the constructor is 0x004DABBC.
// Layout: engine/CTCActionUseBed.h (Ego_r.pdb, byte-packed); CTCActionUseBase owns CDefPointer<CActionUseDef> PActionUseDef at +0x0c.
// Shape: own table store, the body, the members in reverse order, then the implicit destructor of the intermediate base, which stores no table of its own.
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
// Fidelity: scaffolding, not retail (never called): the first user of the class table, compiled for size, so that the copy of the deleting destructor equals its home 0x004DAC1A.
CTCActionUseBed* MakeBed(CThing& thing) { return new CTCActionUseBed(thing); }
}
#pragma optimize("", on)
CTCActionUseBed::~CTCActionUseBed()
{
    RemoveFromGlobalTCs();
}
#pragma optimize("s", on)   // the copies of the template functions, which VC7.1 writes at the end of the file, are compiled for size as their homes are (0x004D696C, 0x004D995F)
