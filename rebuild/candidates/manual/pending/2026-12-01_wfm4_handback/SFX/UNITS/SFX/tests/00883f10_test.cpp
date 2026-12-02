// Behaviour test for 0x00883F10 std::list<CDisplacementMonochromeEffectColourEntry>::_M_create_node (wfm4 SFX, R-WFM4-1 form): the row's
// defines, includes and explicit instantiation verbatim over the engine header; a derived probe of the list reaches the protected member.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
template std::_List_node<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>*
std::list<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>::_M_create_node(
    const NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry&);

#include <cstdio>
#include <cstdlib>
#include <cstring>

typedef NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry Entry;
struct ListProbe : std::list<Entry> {
    std::_List_node<Entry>* Create(const Entry& value) { return _M_create_node(value); }
};
static void check(bool v) { if (!v) { std::puts("00883f10_TEST FAIL"); std::exit(1); } }

int main()
{
    const long frames[] = {0,1,-7,0x7fffffff};
    unsigned int cases = 0;
    ListProbe list;
    for (int i = 0; i != 4; ++i) {
        for (int fade = 0; fade != 2; ++fade) {
            CRGBFloatColour colour(0.25f*i, -1.f, 3.f, float(fade));
            Entry value(colour, frames[i]);
            value.curdurationcount = 5*i + fade;
            value.fadingout = fade != 0;
            std::_List_node<Entry>* node = list.Create(value);
            check(node != 0 && &node->_M_data != &value);
            // A member-wise copy into the node: the dynamic type (vptr), the three CStackEntry fields and the colour.
            check(*reinterpret_cast<void* const*>(&node->_M_data) == *reinterpret_cast<void* const*>(&value));
            check(node->_M_data.curdurationcount == 5*i + fade && node->_M_data.durationcount == frames[i]);
            check(node->_M_data.fadingout == (fade != 0));
            check(!std::memcmp(&node->_M_data.paramcol, &colour, sizeof(colour)));
            // The node owns a copy: the source changes afterwards, the node does not; the list itself is untouched.
            value.paramcol.Initialise(9.f, 9.f, 9.f, 9.f);
            value.durationcount = 99;
            check(node->_M_data.paramcol.G == -1.f && node->_M_data.durationcount == frames[i] && list.empty());
            std::free(node);
            ++cases;
        }
    }
    check(cases == 8);
    std::puts("00883f10_TEST PASS");
    return 0;
}
