// Leaf: ?InsertScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXMABUCScreenFilterParams@CEnvironmentSpellEffectInterface@@ABV?$vector@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@W4ScreenEffectPriority@2@@Z
// Flags: /Gr
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BYPASSCOLORFILTER
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST_SIZE
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_STLP_MAP_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"

namespace NScreenEffect {

void* CScreenEffectPriorityStack::InsertScreenFilterEntry(float dur_secs, const CEnvironmentSpellEffectInterface::CScreenFilterParams& p,
                                                         const ThingGraphicArgPassers& s, ScreenEffectPriority pri)
{
    std::map<CThing*, CScreenFilterEntry::CThingGraphicByPassFlagState> r;
    for (long i = 0; i < static_cast<long>(s.size()); ++i) {
        if (IS_THING_ALIVE(s[i].thing)) {
            NGraphicAppearance::CTCGraphicAppearance* ptc_graphic_appearance = s[i].thing->GetTCGraphicAppearance();
            if (ptc_graphic_appearance) {
                CScreenFilterEntry::CThingGraphicByPassFlagState _r;
                _r.thing = s[i].thing;
                _r.bypassReset = ptc_graphic_appearance->GetByPassColorFilter();
                r[_r.thing.Get()] = _r;
                ptc_graphic_appearance->SetByPassColorFilter(!s[i].bypassSet);
            }
        }
    }

    long d = static_cast<long>(dur_secs * CMainGameComponent::GetConstantFPS());
    ScreenFilterParamStack[pri].push_back(CScreenFilterEntry(d));
    ScreenFilterParamStack[pri].back().param = p;
    ScreenFilterParamStack[pri].back().reset = r;

    CStackEntry* e = &ScreenFilterParamStack[pri].back();
    ScreenFilterKeys.insert(e);

    void* k = e;
    return k;
}
}


#include <cstdio>
#include <cstdlib>
#include <cstring>

long CMainGameComponent::ConstantFPS;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
NScreenEffect::CScreenEffectPriorityStack::~CScreenEffectPriorityStack() {}

typedef NScreenEffect::CScreenEffectPriorityStack Stack;
typedef NGraphicAppearance::CTCGraphicAppearance Graphic;
typedef CEnvironmentSpellEffectInterface::CScreenFilterParams Params;
struct ClockProbe : CMainGameComponent { static void SetRate(long rate) { ConstantFPS = rate; } };
struct ThingProbe : CThing { void Initialise(Graphic* g, bool gone) { PTCGraphicAppearance = g; Dead = gone; } };
struct GraphicProbe : Graphic {
    void Initialise(int count) { ByPassColorFilter = (signed char)count; }
    int Count() const { return ByPassColorFilter; }
};
static int calls[2];
static GraphicProbe* graphics[2];
static void check(bool v) { if (!v) std::abort(); }

// The fixture crosses only the graphics and intelligent-pointer engine boundaries.
// This is the same signed bypass reference count as 004BFB00. Rendering dirtiness is outside this call.
void Graphic::SetByPassColorFilter(bool set) {
    check(this == graphics[0] || this == graphics[1]);
    ++calls[this == graphics[1]];
    if (set) ++ByPassColorFilter;
    else if (ByPassColorFilter > 0) --ByPassColorFilter;
}

// Each tree in this test receives at most two distinct keys. Neither insertion
// can have a red parent. This hook checks that invariant before coloring.
namespace std {
template<> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* node, _Rb_tree_node_base*& root) {
    check(node == root || node->_M_parent->_M_color);
    node->_M_color = false;
    root->_M_color = true;
}
}

static void add(Stack::ThingGraphicArgPassers& args, CThing* thing, bool flag) {
    Stack::CThingGraphicArgPasser arg;
    arg.thing.SetPItem(thing);
    arg.bypassSet = flag;
    args.push_back(arg);
}

int main()
{
    // CThing and graphics instances are externally supplied engine fixtures.
    // The production row reads their PDB-named data fields through its compiled accessors.
    union ThingStorage { double align; unsigned char bytes[sizeof(CThing)]; };
    union GraphicStorage { double align; unsigned char bytes[sizeof(Graphic)]; };
    ThingStorage thingStore[4];
    GraphicStorage graphicStore[2];
    std::memset(thingStore,0,sizeof(thingStore));
    std::memset(graphicStore,0,sizeof(graphicStore));
    ThingProbe* one = reinterpret_cast<ThingProbe*>(&thingStore[0]);
    ThingProbe* two = reinterpret_cast<ThingProbe*>(&thingStore[1]);
    ThingProbe* dead = reinterpret_cast<ThingProbe*>(&thingStore[2]);
    ThingProbe* noGraphic = reinterpret_cast<ThingProbe*>(&thingStore[3]);
    graphics[0] = reinterpret_cast<GraphicProbe*>(&graphicStore[0]);
    graphics[1] = reinterpret_cast<GraphicProbe*>(&graphicStore[1]);
    one->Initialise(graphics[0],false);
    two->Initialise(graphics[1],false);
    dead->Initialise(graphics[0],true);
    noGraphic->Initialise(0,false);
    const float durations[] = {0.0f,-1.25f,1.75f,0.03125f};
    const long rates[] = {30,20,0};
    unsigned int cases = 0;
    for (int rate = 0; rate != 3; ++rate) {
        ClockProbe::SetRate(rates[rate]);
        for (int di = 0; di != 4; ++di) {
            for (int pri = 0; pri != 3; ++pri) {
                for (int variant = 0; variant != 8; ++variant) {
                    Stack stack;
                    char* storage = reinterpret_cast<char*>(&stack);
                    std::list<Stack::CScreenFilterEntry>* lists =
                        reinterpret_cast<std::list<Stack::CScreenFilterEntry>*>(storage + 0x94);
                    std::set<Stack::CStackEntry*>& keys =
                        *reinterpret_cast<std::set<Stack::CStackEntry*>*>(storage + 0xa0);
                    calls[0] = calls[1] = 0;
                    int initial1 = variant & 1, initial2 = (variant & 2) ? 2 : 0;
                    graphics[0]->Initialise(initial1);
                    graphics[1]->Initialise(initial2);
                    Stack::ThingGraphicArgPassers args, empty;
                    if (variant) {
                        add(args,0,true); add(args,dead,true); add(args,noGraphic,true);
                        add(args,one,true); add(args,two,false);
                    }
                    if (variant & 4) add(args,one,false);
                    Params p;
                    p.Alpha = float(variant); p.Saturation = float(di);
                    p.Contrast = float(pri); p.Brightness = float(rate);
                    p.Tint.Initialise(0.2f,-1.f,0.5f,1.f);
                    void* first = stack.InsertScreenFilterEntry(1.f,p,empty,NScreenEffect::SCREEN_EFFECT_PRIORITY_SCRIPT);
                    void* result = stack.InsertScreenFilterEntry(durations[di],p,args,(NScreenEffect::ScreenEffectPriority)pri);
                    Stack::CScreenFilterEntry& entry = lists[pri].back();
                    check(first != result && result == &entry && keys.size() == 2);
                    Stack::CStackEntry* addresses[2] = { (Stack::CStackEntry*)first, &entry };
                    for (int h = 0; h != 2; ++h) {
                        bool found = false;
                        for (std::set<Stack::CStackEntry*>::iterator it = keys.begin(); it != keys.end(); ++it)
                            if (*it == addresses[h]) found = true;
                        check(found);
                    }
                    for (int q = 0; q != 3; ++q)
                        check(lists[q].size() == (unsigned int)((q == pri) + (q == NScreenEffect::SCREEN_EFFECT_PRIORITY_SCRIPT)));
                    check(!entry.curdurationcount && !entry.fadingout && entry.durationcount == (long)(durations[di]*rates[rate]));
                    check(entry.param.Alpha == p.Alpha && entry.param.Saturation == p.Saturation && entry.param.Contrast == p.Contrast &&
                          entry.param.Brightness == p.Brightness && !std::memcmp(&entry.param.Tint,&p.Tint,sizeof(p.Tint)));
                    if (!variant) check(!entry.reset.size() && !calls[0] && !calls[1]);
                    else {
                        check(entry.reset.size() == 2 && entry.reset.find(one) != entry.reset.end() && entry.reset.find(two) != entry.reset.end());
                        check(entry.reset[one].thing.Get() == one && entry.reset[two].thing.Get() == two);
                        check(entry.reset[one].bypassReset == bool((variant&4) || initial1));
                        check(entry.reset[two].bypassReset == bool(initial2));
                        check(graphics[0]->Count() == initial1 + 1 - bool(variant&4));
                        check(graphics[1]->Count() == (initial2 ? initial2-1 : 0));
                        check(calls[0] == 1+bool(variant&4) && calls[1] == 1);
                    }
                    p.Tint.G = 77.f;
                    check(entry.param.Tint.G == -1.f && !((Stack::CScreenFilterEntry*)first)->reset.size());
                    ++cases;
                }
            }
        }
    }
    check(cases == 288);
    std::puts("00881c90_TEST PASS");
    return 0;
}
