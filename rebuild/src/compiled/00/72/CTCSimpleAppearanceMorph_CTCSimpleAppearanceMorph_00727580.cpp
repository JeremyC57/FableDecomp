// CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph(CThing& thing) -- no morph set yet
// Leaf: ??0CTCSimpleAppearanceMorph@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00727580, 33 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800.
// Class tables: 0x012664A4; CTCAppearanceMorphBase 0x01265B34.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CTCSimpleAppearanceMorph.h"

CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph(CThing& thing)
    : CTCAppearanceMorphBase(thing)
{
}
