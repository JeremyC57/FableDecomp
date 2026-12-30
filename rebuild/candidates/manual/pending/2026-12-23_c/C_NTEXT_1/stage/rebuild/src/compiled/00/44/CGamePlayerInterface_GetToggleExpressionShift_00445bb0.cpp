// CGamePlayerInterface::IsToggleExpressionShift() const -- the flag ToggleExpressionShift of the controls definition
// Leaf: ?IsToggleExpressionShift@CGamePlayerInterface@@QBE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00445BB0, 10 bytes.
// PControlsDef +0x7A0, CControlsDef::ToggleExpressionShift +0x4c.
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDEFSTRINGTABLE
class CEnginePrimitivePrepareInfo;
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CControlsDef.h"

bool CGamePlayerInterface::IsToggleExpressionShift() const
{
    return PControlsDef->ToggleExpressionShift;
}
