#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BYPASSCOLORFILTER
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
int main(); int run(int, bool);
#define private private: friend int ::main(); friend int ::run(int, bool); private
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#undef private
#include "engine/CMainGameComponent.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/GFLimit.h"

#ifndef FABLE_TEST_LINK_SUBJECT
#include "008818a0.cpp"
#endif
typedef NScreenEffect::CScreenEffectPriorityStack Stack;
typedef Stack::CStackEntry Entry;
typedef Stack::CScreenFilterEntry Filter;
typedef CEnvironmentSpellEffectInterface::CScreenFilterParams Params;
typedef Entry* Key;
typedef std::_Rb_tree<Key, Key, std::_Identity<Key>, std::less<Key>, std::allocator<Key> > Tree;
long CMainGameComponent::ConstantFPS = 30;
static Entry* active_key;
static void* active_set;
static int erase_calls;
template<> size_t Tree::erase(Key const& key)
{
    ++erase_calls;
    if (this == active_set && active_key == key) {
        active_key = 0;
        return 1;
    }
    return 0;
}
#define CHECK(c) do { if (!(c)) { printf("line %d failed\n", __LINE__); return 1; } } while (0)
// Only the list head and entry fields observed by the game method are initialized.
struct ScreenNode {
    std::_List_node_base links;
    unsigned char storage[sizeof(Filter)];
    Filter* entry() { return (Filter*)storage; }
};
static int lerp_calls;
static float weights[4];
static float blend(float a,float b,float t) { return a + (b - a) * t; }
static Params mixed(const Params& l,const Params& h,float v)
{
    Params out;
    out.Alpha=blend(l.Alpha,h.Alpha,v);
    out.Saturation=blend(l.Saturation,h.Saturation,v);
    out.Contrast=blend(l.Contrast,h.Contrast,v);
    out.Brightness=blend(l.Brightness,h.Brightness,v);
    out.Tint.Initialise(blend(l.Tint.R,h.Tint.R,v),blend(l.Tint.G,h.Tint.G,v),
                        blend(l.Tint.B,h.Tint.B,v),blend(l.Tint.A,h.Tint.A,v));
    return out;
}
#ifndef FABLE_TEST_LINK_LERP
Params CEnvironmentSpellEffectInterface::CScreenFilterParams::LerpTo(const Params& to,float lerp)
{
    if (lerp_calls < 4) weights[lerp_calls]=lerp;
    ++lerp_calls;
    return mixed(*this,to,lerp);
}

#endif
int run(int target, bool registered)
{
    unsigned char stack_storage[sizeof(Stack)]={0};
    Stack* stack=(Stack*)stack_storage;
    std::_List_node_base heads[3];
    ScreenNode nodes[5];
    memset(nodes,0,sizeof(nodes));
    for(int i=0; i<3; ++i) {
        std::_List_node_base* h=&heads[i];
        h->_M_next=h; h->_M_prev=h;
        memcpy(&stack->ScreenFilterParamStack[i],&h,sizeof(h));
    }
    const long current[4]={-1,1,0,7};
    const long duration[4]={2,4,0,2};
    const float expected_lerp[4]={0,0.25f,1,1};
    for(int i=0; i<4; ++i) {
        int priority=i<2?0:2;
        std::_List_node_base* head=&heads[priority];
        std::_List_node_base* n=&nodes[i].links;
        n->_M_next=head; n->_M_prev=head->_M_prev; head->_M_prev->_M_next=n; head->_M_prev=n;
        Filter* entry=nodes[i].entry();
        entry->curdurationcount=current[i];entry->durationcount=duration[i];
        entry->param.Alpha=2+i;entry->param.Saturation=3+i;entry->param.Contrast=4+i;entry->param.Brightness=5+i;
        entry->param.Tint.Initialise(6+i,7+i,8+i,9+i);
    }
    Filter* e=nodes[target].entry();
    Params old[5];for(int i=0; i<5; ++i) old[i]=nodes[i].entry()->param;
    long old_current=e->curdurationcount,old_duration=e->durationcount;
    active_key=registered?e:0;active_set=&stack->ScreenFilterKeys;erase_calls=0;lerp_calls=0;
    stack->DeleteScreenFilterEntry(e,0.75f);
    CHECK(erase_calls==1 && active_key==0 && e->fadingout==registered);
    CHECK(e->curdurationcount==(registered?0:old_current));
    CHECK(e->durationcount==(registered?22:old_duration));
    int expected_calls=registered?(target==4?4:target+1):0;
#ifndef FABLE_TEST_LINK_LERP
    CHECK(lerp_calls==expected_calls);
#endif
    Params expected;
    for(int i=0;i<expected_calls;++i) {
#ifndef FABLE_TEST_LINK_LERP
        CHECK(weights[i]==expected_lerp[i]);
#endif
        expected=mixed(expected,old[i],expected_lerp[i]);
    }
    for(int i=0; i<5; ++i) {
        const Params& want=(registered && target<4 && i==target)?expected:old[i];
        CHECK(!memcmp(&nodes[i].entry()->param,&want,sizeof(want)));
    }
    return 0;
}
int main()
{
    for(int target=0;target<5;++target) for(int ok=0;ok<2;++ok)
        if(run(target,ok!=0))return 1;
    puts("008818a0_TEST PASS");return 0;
}
