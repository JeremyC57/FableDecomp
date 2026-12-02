// Behaviour test for 0x00881780 NScreenEffect::CScreenEffectPriorityStack::InsertDisplacementEntry (wfm4 SFX, R-WFM4-1 form): the row's
// defines, includes and body verbatim over the engine header; the test-only opt-ins below add accessor bodies the checks use
// (set begin / end / size); the external is the frame rate (CMainGameComponent::ConstantFPS).
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

void* NScreenEffect::CScreenEffectPriorityStack::InsertDisplacementEntry(float dur_secs,const CRGBFloatColour& c,ScreenEffectPriority pri)
{
 long d=(long)(dur_secs*CMainGameComponent::GetConstantFPS());
 DisplacementParamStack[pri].push_back(CDisplacementMonochromeEffectColourEntry(c,d));
 CStackEntry* e=&DisplacementParamStack[pri].back();
 DisplacementKeys.insert(e);
 void* k=e;
 return k;
}

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

typedef NScreenEffect::CScreenEffectPriorityStack Stack;
typedef Stack::CDisplacementMonochromeEffectColourEntry Entry;
long CMainGameComponent::ConstantFPS;
struct ClockProbe : CMainGameComponent { static void SetRate(long rate) { ConstantFPS = rate; } };
static void check(bool v) { if (!v) { std::puts("00881780_TEST FAIL"); std::exit(1); } }

// At most two keys go into each set here, so no insertion has a red parent: the hook checks that and colours as _Rebalance would.
namespace std {
template<> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* node, _Rb_tree_node_base*& root) {
    check(node == root || node->_M_parent->_M_color);
    node->_M_color = false;
    root->_M_color = true;
}
}

int main()
{
    const float durations[] = {0.0f,-1.25f,1.75f,0.03125f,2.0f};
    const long rates[] = {30,20,0};
    const Entry probe(CRGBFloatColour(),0);
    unsigned int cases = 0;
    for (int rate = 0; rate != 3; ++rate) {
        ClockProbe::SetRate(rates[rate]);
        for (int di = 0; di != 5; ++di) {
            for (int pri = 0; pri != 3; ++pri) {
                // Only the members the row touches are constructed (the whole stack would need the screen-filter entry's
                // includes): retail offsets (0x00881780: `lea esi,[ebp+eax*4+6Ch]`, `lea ecx,[ebp+78h]`) of
                // DisplacementParamStack[3] and DisplacementKeys, in zeroed storage of the header class's size.
                union { double align; unsigned char bytes[sizeof(Stack)]; } store;
                std::memset(&store,0,sizeof(store));
                char* storage = reinterpret_cast<char*>(&store);
                Stack& stack = *reinterpret_cast<Stack*>(storage);
                std::list<Entry>* lists = reinterpret_cast<std::list<Entry>*>(storage + 0x6c);
                for (int q = 0; q != 3; ++q) new (storage + 0x6c + 4*q) std::list<Entry>();
                std::set<Stack::CStackEntry*>& keys = *new (storage + 0x78) std::set<Stack::CStackEntry*>();
                CRGBFloatColour c1, c2;
                c1.Initialise(0.25f*rate, -1.f, float(di), 1.f);
                c2.Initialise(0.5f, float(pri), 2.f, 0.f);
                void* first = stack.InsertDisplacementEntry(1.f,c1,NScreenEffect::SCREEN_EFFECT_PRIORITY_SCRIPT);
                void* result = stack.InsertDisplacementEntry(durations[di],c2,(NScreenEffect::ScreenEffectPriority)pri);
                Entry& entry = lists[pri].back();
                Entry& head = lists[NScreenEffect::SCREEN_EFFECT_PRIORITY_SCRIPT].front();
                // The handle is the entry's address in its priority list; both handles are keys.
                check(first != result && result == &entry && first == &head && keys.size() == 2);
                Stack::CStackEntry* handles[2] = { (Stack::CStackEntry*)first, &entry };
                for (int h = 0; h != 2; ++h) {
                    bool found = false;
                    for (std::set<Stack::CStackEntry*>::iterator it = keys.begin(); it != keys.end(); ++it)
                        if (*it == handles[h]) found = true;
                    check(found);
                }
                for (int q = 0; q != 3; ++q)
                    check(lists[q].size() == (unsigned int)((q == pri) + (q == NScreenEffect::SCREEN_EFFECT_PRIORITY_SCRIPT)));
                // Fields: frames = (long)(time * fps), the count and flag cleared, the colour copied, the derived vptr in place.
                check(!entry.curdurationcount && !entry.fadingout && entry.durationcount == (long)(durations[di]*rates[rate]));
                check(head.durationcount == rates[rate] && !std::memcmp(&head.paramcol,&c1,sizeof(c1)));
                check(!std::memcmp(&entry.paramcol,&c2,sizeof(c2)));
                check(*reinterpret_cast<void* const*>(&entry) == *reinterpret_cast<void* const*>(&probe));
                // The entry is a copy: changing the argument afterwards leaves it alone.
                c2.Initialise(9.f,9.f,9.f,9.f);
                check(entry.paramcol.R == 0.5f && entry.paramcol.G == float(pri));
                for (int q = 0; q != 3; ++q) lists[q].~list();
                keys.~set();
                ++cases;
            }
        }
    }
    check(cases == 45);
    std::puts("00881780_TEST PASS");
    return 0;
}
