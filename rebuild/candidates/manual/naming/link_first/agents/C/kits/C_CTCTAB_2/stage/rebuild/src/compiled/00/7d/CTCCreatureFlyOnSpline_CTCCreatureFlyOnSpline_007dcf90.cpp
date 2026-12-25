// CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline(CThing& thing) -- no spline, no handles, a step of 0.01 per frame
// Leaf: ??0CTCCreatureFlyOnSpline@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DCF90, 55 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0126F9F4 (retail RTTI .?AVCTCCreatureFlyOnSpline@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureFlyOnSpline.h"

CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline(CThing& thing)
    : CTCBase(thing)
    , Progress(0.0f)
    , DeltaProgress(0.01f)
    , Looping(false)
{
}
