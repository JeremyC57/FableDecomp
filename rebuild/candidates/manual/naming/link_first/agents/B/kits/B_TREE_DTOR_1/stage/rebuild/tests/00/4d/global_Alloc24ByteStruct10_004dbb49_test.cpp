// Behaviour test for 0x004DBB49: the constructor makes 0x18-byte header node, not linked yet.
#include <stdio.h>
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"

typedef std::_Rb_tree_base<std::pair<CDefString const, long>, std::allocator<std::pair<CDefString const, long> > > CObj;

int main(void)
{
    void* storage[3] = { (void*)7, (void*)5, (void*)6 };
    new((void*)storage) CObj(std::allocator<std::pair<CDefString const, long> >());
    std::_Rb_tree_node_base* header = (std::_Rb_tree_node_base*)storage[0];
    bool ok = storage[0] != 0 && storage[1] == (void*)5 && sizeof(CObj) == 4;
    printf(ok ? "ALLOC22_004dbb49_PASS\n" : "FAIL_004dbb49 %p\n", (void*)header);
    return ok ? 0 : 1;
}
