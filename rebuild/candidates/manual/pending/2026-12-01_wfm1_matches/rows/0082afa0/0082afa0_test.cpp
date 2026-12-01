#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_STLP_LIST_BASE_CONVERT_ALLOCATOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
// Flags: /Gr
// Leaf: ?InitialiseRegionExitMarkers@CMiniMapDisplay@@IAEXXZ
// Original iterator scope expansion is visible on mini_map_display.cpp lines 687, 718 and 750.
#define FABLE_RETAIL_MINIMAP_FOR if (false) {} else for
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_STATCLASSTYPENAME
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTCOFLEAFTYPE_BODY
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCDREGIONEXIT_MINIMAPLABEL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUIDEF_MINIMAPMARKERGRAPHICS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_HasTCOfLeafType.h"
#include "engine/CTCDRegionExit.h"
#include "engine/CTCActionUseScriptedHook.h"
#include "engine/CTCQuestCard.h"
#include "engine/CQuestManager.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::InitialiseRegionExitMarkers()
{
    if (PRegion != 0)
    {
        const CWorld& world = CMainGameComponent::Get()->PeekWorld();
        const CWorldMap& world_map = world.PeekWorldMap();
        const long current_region = world_map.GetLoadedRegion();


        std::set<long> core_quest_next_regions;
        std::set<long> optional_quest_next_regions;
        const std::list<CIntelligentPointer<CThing> >& active_quest_cards = CQuestManager::Get().GetActiveQuestCards();
        FABLE_RETAIL_MINIMAP_FOR (std::list<CIntelligentPointer<CThing> >::const_iterator quest_card_it = active_quest_cards.begin(); quest_card_it != active_quest_cards.end(); ++quest_card_it)
        {
            const CThing* pquest_card = quest_card_it->Get();
            if (IS_THING_ALIVE(pquest_card))
            {
                const CTCQuestCard* ptc_quest_card = 0;
                pquest_card->PeekTC(&ptc_quest_card);

                long quest_region_id = world_map.GetRegionNumberFromName(ptc_quest_card->GetRegionName());
                if (quest_region_id > 0)
                {
                    long next_region = world_map.GetNextRegionOnRouteTo(current_region, quest_region_id);
                    if (next_region > 0)
                    {
                        if (ptc_quest_card->IsCore())
                        {
                            core_quest_next_regions.insert(next_region);
                        }
                        else if (ptc_quest_card->IsRouteToAppearOnMinimap())
                        {
                            optional_quest_next_regions.insert(next_region);
                        }
                    }
                }
            }
        }


        std::list<const CThing*> exit_list;
        world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(CTCDRegionExit::StatGetInterfaceType()), exit_list);

        FABLE_RETAIL_MINIMAP_FOR (std::list<const CThing*>::const_iterator it = exit_list.begin(); it != exit_list.end(); ++it)
        {
            const CThing* pthing = *it;

            const CTCDRegionExit* ptcd_region_exit;
            pthing->PeekTCDriver(&ptcd_region_exit);

            if (ptcd_region_exit->IsActive() && !ptcd_region_exit->IsHiddenOnMiniMap())
            {
                long graphic_id = 11;
                long connected_region_id = world_map.GetRegionNumberFromName(ptcd_region_exit->GetNameOfRegionConnectingTo());

                if (pthing->GetScriptName() != "NoQuestRoute")
                {
                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        graphic_id = 12;
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        graphic_id = 13;
                    }
                }

                AddAutoMarker(*pthing, CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[graphic_id]);
            }
        }


        std::list<const CThing*> objects_list;
        world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>(), objects_list);

        FABLE_RETAIL_MINIMAP_FOR (std::list<const CThing*>::const_iterator it = objects_list.begin(); it != objects_list.end(); ++it)
        {
            const CThing* pthing = *it;

            const CTCActionUseScriptedHook* ptc_scripted_hook;
            pthing->PeekTC(&ptc_scripted_hook);
            if (!ptc_scripted_hook->IsHiddenOnMiniMap())
            {
                CThing* pentrance = ptc_scripted_hook->GetPEntranceConnectedTo();
                if (IS_THING_ALIVE(pentrance))
                {
                    long graphic_id = 11;
                    long connected_region_id = world_map.GetRegionNumberMapIsIn(world_map.GetMapNumberAt(pentrance->GetPos()));

                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        graphic_id = 12;
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        graphic_id = 13;
                    }

                    AddAutoMarker(*pthing, CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[graphic_id]);
                }
            }
        }
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int live_strings;
static const char* chars(const CCharString& str) {
    CCharStringData* data;memcpy(&data,&str,sizeof(data));return data?data->Data.PeekData():"";
}
CCharString::CCharString(const char* text,long length) : PStringData(0) {
    if (!text) return;
    if (length<0) length=(long)strlen(text);
    PStringData=(CCharStringData*)malloc(sizeof(CCharStringData));memset(PStringData,0,sizeof(CCharStringData));
    char* copy=(char*)malloc(length+1);memcpy(copy,text,length);copy[length]=0;
    memcpy(PStringData,&copy,sizeof(copy));memcpy((char*)PStringData+4,&length,sizeof(length));
    long one=1;memcpy((char*)PStringData+sizeof(CBasicString<char>),&one,sizeof(one));++live_strings;
}
static long change_references(CCharStringData* p,long delta) {
    char* field=(char*)p+sizeof(CBasicString<char>);long n;memcpy(&n,field,sizeof(n));n+=delta;memcpy(field,&n,sizeof(n));return n;
}
CCharString::CCharString(const CCharString& rhs) : PStringData(rhs.PStringData) { if(PStringData) change_references(PStringData,1); }
CCharString::~CCharString() {
    if (PStringData && change_references(PStringData,-1)==0) { free((void*)PStringData->Data.PeekData());free(PStringData);--live_strings; }
}

template<> long FABLE_FASTCALL CBasicString<char>::Compare(const char* a,const char* b) { return strcmp(a,b); }
bool CCharString::operator!=(const char* text) const { return strcmp(chars(*this),text)!=0; }

template<class T> union Storage {double align;unsigned char bytes[sizeof(T)];};
static Storage<CWorldMap> terrain;
static Storage<CWorld> world_store;
static Storage<CMainGameComponent> component;
static Storage<CQuestManager> quests;
static Storage<CThingSearchTools> search;
static Storage<CPlayerGuiDef> gui;
static Storage<CMiniMapDisplay> display;
static Storage<CPlayerGui> player;
CMainGameComponent* CMainGameComponent::PMainGameComponent=(CMainGameComponent*)component.bytes;
template<class T> static CCountedPointer<T> borrowed(T* p) { CCountedPointer<T> value;value.Data=p;return value; }
template<> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass=borrowed((CQuestManager*)quests.bytes);
static bool err;
static int runs,relation_checks,created_handles,live_handles;
static void require(bool v,int line) {if(!v){if(!err)printf("case %d failed at test line %d\n",runs,line);err=true;}}
#define EXPECT(v) require((v),__LINE__)
static void ptr(void* base,int off,void* val) {memcpy((char*)base+off,&val,sizeof(val));}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {++created_handles;++live_handles;}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){--live_handles;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item){PData=(CBaseObjectPointer*)item;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return (CBaseObject*)PData;}

// STLport 4.6.2 _tree.c. The production insert calls the original balancing boundary.
namespace std {
static void rotateLeft(_Rb_tree_node_base* __x, _Rb_tree_node_base*& __root)
{
  _Rb_tree_node_base* __y = __x->_M_right;
  __x->_M_right = __y->_M_left;
  if (__y->_M_left !=0)
    __y->_M_left->_M_parent = __x;
  __y->_M_parent = __x->_M_parent;

  if (__x == __root)
    __root = __y;
  else if (__x == __x->_M_parent->_M_left)
    __x->_M_parent->_M_left = __y;
  else
    __x->_M_parent->_M_right = __y;
  __y->_M_left = __x;
  __x->_M_parent = __y;
}

static void rotateRight(_Rb_tree_node_base* __x, _Rb_tree_node_base*& __root)
{
  _Rb_tree_node_base* __y = __x->_M_left;
  __x->_M_left = __y->_M_right;
  if (__y->_M_right != 0)
    __y->_M_right->_M_parent = __x;
  __y->_M_parent = __x->_M_parent;

  if (__x == __root)
    __root = __y;
  else if (__x == __x->_M_parent->_M_right)
    __x->_M_parent->_M_right = __y;
  else
    __x->_M_parent->_M_left = __y;
  __y->_M_right = __x;
  __x->_M_parent = __y;
}

template<> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* __x, 
			       _Rb_tree_node_base*& __root)
{
  __x->_M_color = false;
  while (__x != __root && __x->_M_parent->_M_color == false) {
    if (__x->_M_parent == __x->_M_parent->_M_parent->_M_left) {
      _Rb_tree_node_base* __y = __x->_M_parent->_M_parent->_M_right;
      if (__y && __y->_M_color == false) {
        __x->_M_parent->_M_color = true;
        __y->_M_color = true;
        __x->_M_parent->_M_parent->_M_color = false;
        __x = __x->_M_parent->_M_parent;
      }
      else {
        if (__x == __x->_M_parent->_M_right) {
          __x = __x->_M_parent;
          rotateLeft(__x, __root);
        }
        __x->_M_parent->_M_color = true;
        __x->_M_parent->_M_parent->_M_color = false;
        rotateRight(__x->_M_parent->_M_parent, __root);
      }
    }
    else {
      _Rb_tree_node_base* __y = __x->_M_parent->_M_parent->_M_left;
      if (__y && __y->_M_color == false) {
        __x->_M_parent->_M_color = true;
        __y->_M_color = true;
        __x->_M_parent->_M_parent->_M_color = false;
        __x = __x->_M_parent->_M_parent;
      }
      else {
        if (__x == __x->_M_parent->_M_left) {
          __x = __x->_M_parent;
          rotateRight(__x, __root);
        }
        __x->_M_parent->_M_color = true;
        __x->_M_parent->_M_parent->_M_color = false;
        rotateLeft(__x->_M_parent->_M_parent, __root);
      }
    }
  }
  __root->_M_color = true;
}
}
struct Access : CMiniMapDisplay { using CMiniMapDisplay::InitialiseRegionExitMarkers; };
enum {N=32};
struct Sample {
    Storage<CThing> object;
    Storage<CTCQuestCard> card;
    Storage<CTCDRegionExit> exit;
    Storage<CTCActionUseScriptedHook> hook;
    C3DVector point;
    std::pair<ETCInterfaceType,CTCBase*> mapping;
    CCharString* region;
    bool core,optional,filter_type;
};
static Sample samples[N];static int used;static std::list<CClass*>* objects;
static long graphics[14],loaded_queries;
static CThing* thing(int i){return (CThing*)samples[i].object.bytes;}
static int index_of(const void* p) {
    for(int i=0;i<used;++i)if(p==thing(i)||p==samples[i].card.bytes||p==samples[i].exit.bytes||p==samples[i].hook.bytes)return i;
    abort();return 0;
}
static int item(ETCInterfaceType type,void* component,unsigned char flags,const char* script) {
    int i=used++;Sample& sample=samples[i];memset(sample.object.bytes,0,sizeof(CThing));
    sample.object.bytes[0x91]=flags;unsigned slot=(unsigned)type;
    ((unsigned long*)(sample.object.bytes+0x20))[slot/32]|=1UL<<(slot%32);
    sample.mapping.first=type;sample.mapping.second=(CTCBase*)component;
    ptr(thing(i),0x44,&sample.mapping);ptr(thing(i),0x48,&sample.mapping+1);
    ptr(thing(i),0x5c,component);
    new(sample.object.bytes+0x74) CCharString(script);return i;
}
const C3DVector& CThing::GetPos()const{return samples[index_of(this)].point;}
long CWorldMap::GetLoadedRegion()const{EXPECT(this==(CWorldMap*)terrain.bytes);++loaded_queries;return 5;}
long CWorldMap::GetRegionNumberFromName(const CCharString& name) const {return atoi(chars(name));}
long CWorldMap::GetNextRegionOnRouteTo(long from,long to)const{EXPECT(from==5 && to>0);++relation_checks;return to-100;}
long CWorldMap::GetRegionNumberMapIsIn(long map)const{return map-200;}
bool CTCQuestCard::IsCore()const{return samples[index_of(this)].core;}
bool CTCQuestCard::IsRouteToAppearOnMinimap()const{return samples[index_of(this)].optional;}
CCharString CTCQuestCard::GetRegionName()const{return *samples[index_of(this)].region;}
const CCharString& CTCDRegionExit::GetNameOfRegionConnectingTo()const{return *samples[index_of(this)].region;}
const std::list<CClass*>& CThingSearchTools::PeekClassList()const{EXPECT(this==(CThingSearchTools*)search.bytes);return *objects;}
bool CThingFilter_HasTC::operator()(const CThing& t) const {return t.HasTC(Type);}
const CPlayerGuiDef& FABLE_FASTCALL CPlayerGui::PeekGuiDef(){return *(const CPlayerGuiDef*)gui.bytes;}
struct FakeWorld {const CWorldMap& peek()const{return *(const CWorldMap*)terrain.bytes;}};
struct FakeTerrain {long number(const C3DVector& p)const{return (long)p.X;}};
struct FakeHook {CCharString name()const{return CCharString(samples[index_of(this)].filter_type?"CTCActionUseScriptedHook":"OtherHook");}};
template<class M> static void method(void** table,unsigned slot,M address){typedef char Single[sizeof(address)==sizeof(void*)?1:-1];(void)sizeof(Single);memcpy(table+slot,&address,4);}
static void card(std::list<CIntelligentPointer<CThing> >& cards,CCharString* name,bool core,bool optional,bool dead) {
    int i=item((ETCInterfaceType)0x6c,samples[used].card.bytes,dead?13:12,"card");
    samples[i].region=name;samples[i].core=core;samples[i].optional=optional;
    CIntelligentPointer<CThing> handle(thing(i));cards.push_back(handle);
}
static int gate(CCharString* region,bool active,bool hidden,const char* script,unsigned char flags=12) {
    int i=item((ETCInterfaceType)0x64,samples[used].exit.bytes,flags,script);
    samples[i].region=region;samples[i].exit.bytes[0xc]=active;samples[i].exit.bytes[0x29]=hidden;
    objects->push_back((CClass*)thing(i));return i;
}
static int hook(void** table,CThing* entrance,bool hidden,bool matches) {
    int i=item((ETCInterfaceType)0xc2,samples[used].hook.bytes,12,"hook");
    ptr(samples[i].hook.bytes,0,table);samples[i].hook.bytes[0x4d]=hidden;
    ptr(samples[i].hook.bytes,0x24,entrance);samples[i].filter_type=matches;objects->push_back((CClass*)thing(i));return i;
}
static void test(int mask) {
    ++runs;used=0;loaded_queries=relation_checks=0;
    std::list<CClass*> all;objects=&all;std::list<CIntelligentPointer<CThing> > cards;
    std::list<CMiniMapDisplay::CMarkerInfo> markers;
    void* cgs[14]={0};method(cgs,13,&FakeWorld::peek);
    void* tmap[17]={0};method(tmap,16,&FakeTerrain::number);
    void* hmap[23]={0};method(hmap,22,&FakeHook::name);
    ptr(world_store.bytes,0,cgs);ptr(world_store.bytes,0x20,search.bytes);ptr(terrain.bytes,0,tmap);
    ptr(component.bytes,0x24,world_store.bytes);ptr(display.bytes,0xb8,(mask&1)?terrain.bytes:0);
    memcpy(quests.bytes+0x5c,&cards,4);memcpy(display.bytes+0x20,&markers,4);
    long* begin=graphics;long* finish=graphics+14;ptr(gui.bytes,0x958,begin);ptr(gui.bytes,0x95c,finish);ptr(gui.bytes,0x960,finish);
    graphics[11]=41;graphics[12]=(mask&2)?0:62;graphics[13]=(mask&4)?-1:73;
    CCharString one("101"),two("102"),three("103"),bad("0"),r1("1"),r2("2"),r3("3");
    CCharString no_route("50");
    int g1=-1,g2=-1,g3=-1,go=-1,h1=-1,h2=-1;
    if(mask&8) {
        CIntelligentPointer<CThing> null_card;cards.push_back(null_card);
        card(cards,&three,false,false,false);card(cards,&one,true,false,false);card(cards,&one,false,true,false);card(cards,&two,false,true,false);
        card(cards,&three,true,false,true);card(cards,&bad,true,false,false);card(cards,&no_route,true,false,false);
    }
    if(mask&16) {
        g1=gate(&r1,true,false,"door one");g2=gate(&r2,true,false,"door two");go=gate(&r1,true,false,"NoQuestRoute");
        gate(&r3,false,false,"inactive");gate(&r3,true,true,"hidden");g3=gate(&r3,true,false,"door three");
        gate(&r1,true,false,"not in scans",0);
    }
    if(mask&32) {
        int target=item((ETCInterfaceType)0,0,12,"entrance");samples[target].point.X=201;
        h1=hook(hmap,thing(target),false,true);h2=hook(hmap,0,false,true);
        if(mask&64) {ptr(samples[h2].hook.bytes,0x24,thing(target));samples[h2].filter_type=false;}
        hook(hmap,thing(target),true,true);
        int dead=item((ETCInterfaceType)0,0,13,"dead entrance");hook(hmap,thing(dead),false,true);
    }
    ((Access*)display.bytes)->InitialiseRegionExitMarkers();
    EXPECT(loaded_queries==((mask&1)?1:0));EXPECT(relation_checks==((mask&1)&&(mask&8)?5:0));
    int indices[]={g1,g2,go,g3,h1};long icons[]={graphics[(mask&8)?12:11],graphics[(mask&8)?13:11],graphics[11],graphics[11],graphics[(mask&8)?12:11]};
    std::list<CMiniMapDisplay::CMarkerInfo>::iterator it=markers.begin();
    if(mask&1) for(int i=0;i<5;++i)if(indices[i]>=0 && icons[i]>0) {
        EXPECT(it!=markers.end());if(it==markers.end())break;
        EXPECT(it->PThing.Get()==thing(indices[i]) && it->GraphicIndex==icons[i] && it->AutoMarker);++it;
    }
    EXPECT(it==markers.end());
    for(int i=0;i<used;++i)((CCharString*)(samples[i].object.bytes+0x74))->~CCharString();
}
int main() {
    for(int mask=0;mask<128;++mask){test(mask);EXPECT(live_handles==0 && live_strings==0);}
    if(err)return 1;puts("0082afa0_TEST PASS");return 0;
}
