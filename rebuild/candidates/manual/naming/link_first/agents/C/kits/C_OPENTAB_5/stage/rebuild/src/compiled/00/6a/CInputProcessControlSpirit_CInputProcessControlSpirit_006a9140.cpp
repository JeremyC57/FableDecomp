// CInputProcessControlSpirit::CInputProcessControlSpirit(const CInputProcessGameBaseInit&) -- the input process that steers a spirit: no creature yet
// Leaf: ??0CInputProcessControlSpirit@@QAE@ABVCInputProcessGameBaseInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A9140, 43 bytes, `ret 4`. Class table: 0x0125D110 (RTTI .?AVCInputProcessControlSpirit@@). One call, at 0x004896B4 in 0x00488D10.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CInputProcessGameBase::CInputProcessGameBase 0x00687A30, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#include "engine/CInputProcessControlSpirit.h"

CInputProcessControlSpirit::CInputProcessControlSpirit(const CInputProcessGameBaseInit& init)
    : CInputProcessGameBase(init)
{
}
