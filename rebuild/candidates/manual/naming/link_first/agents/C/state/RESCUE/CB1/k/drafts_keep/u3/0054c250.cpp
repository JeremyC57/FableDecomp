// Leaf: ?Initialise@CListArrow@NUISystem@@UAEXXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CLISTARROW_OVERRIDES
#define FABLE_RETAIL_CLISTARROW_MEMBERS
#include "engine/NUISystem_CListArrow.h"
namespace NUISystem {
void CListArrow::Initialise()
{
    CSprite::Initialise();
    Internal = false;
}
}
