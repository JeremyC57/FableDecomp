// Leaf: ?GetInterfaceType@CTCTavernBar@@UBE?AW4ETCInterfaceType@@XZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CTCTavernBar.h"

ETCInterfaceType CTCTavernBar::GetInterfaceType() const
{
    return TCI_TAVERN_BAR;
}
