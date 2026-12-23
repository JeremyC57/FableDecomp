// Behaviour test for 0x004DF974: the constructor makes an empty map: red header node linked to itself, count 0.
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"

typedef CFireEffectCreationSet::TContainmentMap CObj;

int main(void)
{
    void* storage[3] = { (void*)7, (void*)5, (void*)6 };
    new((void*)storage) CObj;
    std::_Rb_tree_node_base* header = (std::_Rb_tree_node_base*)storage[0];
    bool ok = storage[1] == 0 && header->_M_color == false && header->_M_parent == 0 && header->_M_left == header && header->_M_right == header && sizeof(CObj) == 12;
    printf(ok ? "004df974_TEST PASS\n" : "FAIL_004df974 %p\n", (void*)header);
    return ok ? 0 : 1;
}
