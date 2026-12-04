// Leaf: ?GetClassTypeName@CTCTavernBar@@UBE?AVCCharString@@XZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCTAVERNBAR_INLINE_CLASS_NAME
#include "fable_string.h"
#include "engine/CTCTavernBar.h"

CCharString CTCTavernBar::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
