// Flags: /O2 /Oy /W3
// Leaf: ?GetTutorialCategory@CTCActionUseBase@@QBE?AW4ETutorialCategory@@XZ
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
#define FABLE_RETAIL_CACTIONUSEDEF_TUTORIAL_CATEGORY_PASS33
#include "engine/CActionUseDef.h"
#include "engine/CTCActionUseBase.h"

ETutorialCategory CTCActionUseBase::GetTutorialCategory() const
{
    return PActionUseDef->TutorialCategory;
}
