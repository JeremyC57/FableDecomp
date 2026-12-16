#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
class CTCInventoryAbilities {
public:
    enum EUISpellCategory { UI_SPELL_CATEGORY_0 };
};
namespace NUISystem { class CComponent; }

template NUISystem::CComponent*& std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent* >::operator[](CTCInventoryAbilities::EUISpellCategory const&);