// CEventHitBase::~CEventHitBase() -- this class's vtable (0x01272344), the counted pointer at +0x8 released (the count block's references decremented, the object destroyed through the block's function and the block freed at zero; object and block then cleared), then the CEventBase base's inline destructor stores its vtable (0x0124F2C4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811BE0, length 80 bytes.
// Leaf: ??1CEventHitBase@NEntityEvents@@UAE@XZ
// Shape: the user-written virtual destructor (both PDBs), empty body, `this` in esi, the counted pointer's destructor inlined, `ret`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CHitParameters.h"
#pragma optimize("s", on)   // 0x0057A502, the deleting destructor of CEventBase, ends in `pop ecx`
#include "engine/NEntityEvents_CEventHitBase.h"
#pragma optimize("", on)

NEntityEvents::CEventHitBase::~CEventHitBase()
{
}
