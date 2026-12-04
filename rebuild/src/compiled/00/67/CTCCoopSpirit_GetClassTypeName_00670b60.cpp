// Leaf: ?GetClassTypeName@CTCCoopSpirit@@UBE?AVCCharString@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CTCCoopSpirit.h"

CCharString CTCCoopSpirit::GetClassTypeName() const
{
    return StatGetClassTypeName();
}