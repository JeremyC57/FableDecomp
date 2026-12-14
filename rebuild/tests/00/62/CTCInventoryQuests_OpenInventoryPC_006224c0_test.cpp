#ifdef FABLE_QUEST_MENU_MODEL_ONLY
#ifdef FABLE_TEST_LINK_SUBJECT
// The fixture drives the candidate's actual VC7.1 thiscall entry point. The UI
// objects expose only the slots used by the stock opener. Undeclared calls fail.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct Obj { unsigned long w[128]; };
template<class T> T& at(Obj& o,int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&o)+offset);
}
template<class T> struct Vec { T* first;T* last;T* end; };
struct Handle { void** table; Obj* thing; };
struct Pair { long id; Obj* thing; };
Obj inv,game,display,engine,players,player,hero,parent,ui,gui,info,screen,sound,mouse,menu,child[9],building,centre,cards[3];
Obj* held[3];
Pair mapEntry; Obj* cardList[3]; Obj treeHeader,rootNode;
void* stateTable[125],*engineTable[77],*uiTable[28],*soundTable[47],*subTable[4],*mainTable[51],*observerTable[4],*handleTable[1];
unsigned flags,created,finds,observed,registered,positioned,built,assigned,faded,freed,stored,opens,setCategories,inits,cardQueries,installs,changes;
long cardCount,category;
bool firstScreen,secondScreen,guild,soundOn,treeActive;
int treeErases,screenQueries;
extern "C" { unsigned long unusedFixtureData[32]; Obj* gameGlobal=&game; Obj* guiGlobal=&gui; Obj* soundGlobal; }
extern "C" void __fastcall openPC(Obj*,void*);
extern "C" void __fastcall capture(Obj* self,void*) { assert(self==&inv); }
extern "C" void __fastcall scene(Obj* self,void*,bool enabled) { assert(self==&engine && !enabled); }
extern "C" Obj* __fastcall uiInstance() {return &ui;}
extern "C" Obj* __fastcall mainPlayer(Obj* self,void*) {assert(self==&players);return &player;}
extern "C" Obj* __fastcall creature(Obj* self,void*) {assert(self==&player);return &hero;}
extern "C" void __fastcall setPlayer(Obj* self,void*,Obj* who) {
    assert(self==&ui && who==(assigned ? &parent : &hero));++assigned;
}
extern "C" bool __fastcall inventoryScreen(Obj* self,void*) {
    assert(self==reinterpret_cast<Obj*>(inv.w+0x130/4));return screenQueries++ ? secondScreen : firstScreen;
}
extern "C" int __fastcall screenType(Obj* self,void*) { return self==&screen ? 3 : 8; }
extern "C" bool __fastcall validGuild(Obj* self,void*) {assert(self==&inv);return guild;}
extern "C" void __fastcall fade(Obj* self,void*,unsigned mask,float level,float duration) {
    const unsigned masks[]={16,64,128};assert(self==&sound && faded<3 && mask==masks[faded] && !level && duration==500);++faded;
}
extern "C" void __fastcall opened() {++opens;}
extern "C" Obj* __fastcall information(Obj* self,void*) {assert(self==&gui);return &info;}
extern "C" Obj* __fastcall current(Obj* self,void*) {assert(self==&info);return &screen;}
extern "C" void __fastcall selectScreen(Obj* self,void*,int type) {assert(self==&info && type==8);}
extern "C" void __fastcall initCards(Obj* self,void*) {assert(self==&inv);at<long>(*self,0x150)=cardCount;}
extern "C" long __fastcall getCat(Obj* self,void*) {assert(self==&inv);return category;}
extern "C" void __fastcall setCat(Obj* self,void*,long val) {assert(self==&inv && val==cardCount-1);++setCategories;}
extern "C" void __fastcall openBase(Obj* self,void*) {assert(self==&inv);++installs;}
extern "C" void __fastcall setInv(Obj* self,void*,Obj* value) {assert(self==&ui && value==&inv);}
extern "C" char** __fastcall textCtor(char** self,void*,char* txt,long len) {assert(len==-1);*self=txt;return self;}
extern "C" void __fastcall textDtor(char** self,void*) {*self=0;}
extern "C" Obj* __fastcall makeUI(Obj* self,void*,const char** name,bool flag) {
    assert(self==&ui && !flag && !strcmp(*name,created?"PC_QUESTS_SELECTION_MENU":"UI_MOUSE_POINTER"));
    return created++ ? &menu : &mouse;
}
extern "C" void __fastcall initUI(Obj* self,void*) {assert(self==(inits ? &menu : &mouse));++inits;}
static const char* names[]={"SCROLL_LIST_UP","SCROLL_DESCRIPTION_UP","SCROLL_LIST_DOWN","SCROLL_DESCRIPTION_DOWN","PC_UI_MAP_FRAME","PC_TITLE_QUEST_SELECTION","PC_DESCRIPTION_VIEWPORT","PC_BACK_CLICKABLE","PC_CLOSE_CLICKABLE"};
extern "C" Obj* __fastcall find(Obj* self,void*,const char* text) {
    assert(self==&menu && finds<9 && !strcmp(text,names[finds]));
    unsigned n=finds++;return n==4 || n==5 || (flags&(1<<n)) ? &child[n] : 0;
}
extern "C" void __fastcall observe(void* self,void*,int event) {
    assert(event==25);for (unsigned i=0;i<9;++i) if (self==child[i].w+1) {observed|=1<<i;return;}assert(false);
}
extern "C" void __fastcall registerChild(Obj* self,void*,void* observer) {
    assert(self==&ui);if (observer==child[7].w+1) registered|=128;else {assert(observer==child[8].w+1);registered|=256;}
}
extern "C" void __fastcall position(Obj* self,void*,Obj* target) {
    assert(self==&child[4] && target==&child[positioned ? 6:5]);++positioned;
}
extern "C" Obj* __fastcall getBuilding(Obj* self,void*) {
    assert(self==&inv);return flags&2 ? &building : 0;
}
extern "C" bool __fastcall getCards(Obj* self,void*,Vec<Handle>* dest) {
    assert(self==&centre);++cardQueries;
    int n=flags&4 ? 3 : 0;
    if (n) {
        dest->first=(Handle*)malloc(n*sizeof(Handle));dest->last=dest->end=dest->first+n;
        for (int i=0;i<n;++i) {dest->first[i].table=handleTable;dest->first[i].thing=cardList[i];}
    }
    return true;
}
extern "C" void* __fastcall handleRelease(Handle* self,void*,unsigned remove) {assert(!remove);++freed;return self;}
extern "C" Obj* __fastcall getItem(Handle* self,void*) {return self->thing;}
extern "C" void __fastcall eraseTree(void*,void*,Obj* node) {assert(node==&rootNode);++treeErases;}
extern "C" void* __fastcall eraseDisplay(Vec<Handle>* self,void*,Handle* first,Handle* last) {
    assert(self==&at<Vec<Handle> >(inv,0x178) && first==self->first && last==self->last);
    self->last=first;return first;
}
extern "C" void __fastcall addPtr(Vec<Obj*>* vec,void*,Obj** pos,Obj* const* value,const void*,unsigned count,bool atEnd) {
    assert(pos==vec->last && count==1 && atEnd);
    unsigned used=vec->first ? unsigned(vec->last-vec->first) : 0;
    Obj** data=(Obj**)realloc(vec->first,(used+3)*sizeof(Obj*));assert(data);
    data[used]=*value;vec->first=data;vec->last=data+used+1;vec->end=data+used+3;
}
extern "C" void __fastcall buildList(Obj* self,void*,Obj* parentArg,const Vec<Obj*>& quests,Obj* list,int type,Obj* frame) {
    assert(self==&inv && !parentArg && list==&menu && type==0 && !frame);++built;
    unsigned n=0;
    if ((flags&2) && !(flags&8) && (flags&4)) {
        for(int i=0;i<3;++i) if(cardList[i] && !at<unsigned char>(*cardList[i],0x91)) {
            assert(quests.first+n<quests.last && quests.first[n]==cardList[i]);++n;
        }
    }
    assert((n && quests.last==quests.first+n) || (!n && quests.first==quests.last));
}
extern "C" void __fastcall state(Obj* self,void*,int id) {assert(self==&menu && id==5);++changes;}
void setup() {
    mainTable[49]=(void*)&validGuild;subTable[2]=(void*)&screenType;subTable[3]=(void*)&inventoryScreen;
    engineTable[76]=(void*)&scene;uiTable[26]=(void*)&setPlayer;uiTable[17]=(void*)&setInv;uiTable[2]=(void*)&registerChild;
    soundTable[46]=(void*)&fade;stateTable[3]=(void*)&find;stateTable[43]=(void*)&initUI;
    stateTable[48]=(void*)&state;stateTable[124]=(void*)&position;observerTable[3]=(void*)&observe;
    handleTable[0]=(void*)&handleRelease;
    at<Obj*>(game,0x28)=&display;at<Obj*>(display,0x2c)=&engine;at<void**>(engine,0)=engineTable;
    at<Obj*>(game,0x1c)=&players;at<void**>(ui,0)=uiTable;at<void**>(screen,0)=subTable;
    at<void**>(sound,0)=soundTable;at<void**>(mouse,0)=at<void**>(menu,0)=stateTable;
    for (unsigned c=0;c<9;++c) {at<void**>(child[c],0)=stateTable;at<void**>(child[c],4)=observerTable;}
    mapEntry.id=106;mapEntry.thing=&centre;at<unsigned long>(building,0x2c)=0x400;
    Vec<Pair>& map=at<Vec<Pair> >(building,0x44);
    map.first=&mapEntry;map.last=map.end=&mapEntry+1;
}
void scenario(unsigned f,unsigned categoryVariant) {
    flags=f; memset(&inv,0,sizeof(inv));
    firstScreen=(f&1)!=0;secondScreen=categoryVariant&1;guild=f&16;soundOn=f&32;treeActive=f&64;
    soundGlobal=soundOn ? &sound : 0;
    at<Obj*>(inv,4)=&parent;at<void**>(inv,0)=mainTable;at<void**>(inv,0x130)=subTable;
    at<float>(inv,0x184)=17.5f;
    at<Obj*>(inv,0x16c)=&treeHeader;at<Obj*>(treeHeader,4)=&rootNode;at<unsigned>(inv,0x170)=treeActive ? 1 : 0;
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
    Obj* ownedNode=treeActive ? static_cast<Obj*>(calloc(1,sizeof(Obj))) : 0;
    at<Obj*>(treeHeader,4)=ownedNode;
#endif
    cardCount=long(categoryVariant%3);category=long(categoryVariant/2)-1;
    at<unsigned char>(building,0x91)=bool(f&8);
    cardList[0]=0;cardList[1]=&cards[1];cardList[2]=&cards[2];at<unsigned char>(cards[1],0x91)=bool(f&16);
    created=finds=observed=registered=positioned=built=assigned=faded=freed=stored=opens=setCategories=inits=cardQueries=installs=changes=0;
    treeErases=screenQueries=0;
    Vec<Obj*>& components=at<Vec<Obj*> >(inv,0x0c);
    if (!(f&256)) {
        components.first=components.last=(Obj**)malloc(4*sizeof(Obj*));
        components.end=components.first+4;
    }
    openPC(&inv,0);
    assert(installs==1 && assigned==(firstScreen?1:2) && screenQueries==2);
    assert(opens==!firstScreen && faded==(!firstScreen && soundOn ? 3:0));
    assert(at<float>(inv,0x184)==0 && at<bool>(inv,0x14c)==guild && at<bool>(inv,0x157)==firstScreen);
    assert(at<long>(inv,0x168)==(firstScreen?-1:3) && setCategories==(cardCount>0 && category>cardCount-1));
    if (secondScreen) assert(!created && !finds && !built && !changes && components.first==components.last);
    else {
        assert(created==2 && finds==9 && inits==2 && changes==1 && built==1);
        assert(observed==(f&0x18f) && registered==(f&0x180) && positioned==1+bool(f&64));
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
        assert(treeErases==0 && at<unsigned>(inv,0x170)==0);
        if(treeActive) assert(!at<Obj*>(treeHeader,4) && at<Obj*>(treeHeader,8)==&treeHeader && at<Obj*>(treeHeader,12)==&treeHeader);
#else
        assert(treeErases==treeActive && at<unsigned>(inv,0x170)==0);
#endif
        assert(cardQueries==((f&2) && !(f&8)) && freed==(cardQueries && (f&4)?3:0));
        assert(components.last==components.first+2 && components.first[0]==&menu && components.first[1]==&mouse);
    }
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
    if (secondScreen) free(ownedNode);
#endif
    free(components.first);
}
int main() {
    setup();
    for(unsigned bits=0;bits<512;++bits)
        for(unsigned variant=0;variant<8;++variant) scenario(bits,variant);
    puts("4096 quest menu scenarios");
    puts("006224c0_TEST PASS");
}
extern "C" void __fastcall addComponent(Vec<Obj*>* vec,void* d,Obj** pos,Obj* const* value,const void* tag,unsigned count,bool end) {
    addPtr(vec,d,pos,value,tag,count,end);
}

#else
// Production-body model of the PC quest opener and its UI observations.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
namespace QuestOpenTest {
void check(bool v){if(!v)std::abort();}
#define FABLE_RETAIL_ASSERT(v) check(v)
unsigned f,visited,screenQueries,frames,menus,selected,baseCalls,captured,engineCalls,built,recorded,changes,initList,initMouse,registered,selectionSet,fades;
struct CThing;struct CTCHeroCentre;struct CTCQuestCard{};
template<class T> struct CIntelligentPointer{T* p;CIntelligentPointer(T* v=0):p(v){}T* operator->()const{return p;}T* Get()const{return p;}};
struct CThing{bool alive;int id;bool GetTC(CTCHeroCentre**);bool GetTC(CTCQuestCard** c){static CTCQuestCard q;*c=&q;return true;}}hero,parent,building,cards[3];
bool IS_THING_ALIVE(CThing* t){return t&&t->alive;}
bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p){return IS_THING_ALIVE(p.p);}
struct CTCHeroCentre{void GetQuestCards(std::vector<CIntelligentPointer<CThing> >& c){for(int i=0;i<3;++i)c.push_back(&cards[i]);}}centre;
bool CThing::GetTC(CTCHeroCentre** c){check(this==&building);*c=&centre;return true;}
struct Sound{void SetGainFader(int mask,float level,float duration){int v[]={16,64,128};check(fades<3&&v[fades]==mask&&level==0&&duration==500);++fades;}}sound,*PSoundManager;
namespace NHeroInformationScreens{enum {NULL_SCREEN_TYPE=-1};}
enum{QUEST_SCREEN_TYPE_AVAILABLE=3};
struct CPlayerGui{
    static CPlayerGui& Get(){static CPlayerGui g;return g;}CPlayerGui* GetPHeroInfoScreensManager(){return this;}CPlayerGui* GetCurrentScreen(){return this;}
    int GetScreenType(){return 7;}void SelectScreenOfType(int s){check(s==11);++selected;}
};
struct CMainGameComponent{
    static CMainGameComponent* Get(){static CMainGameComponent g;return &g;}
    CMainGameComponent& GetDisplayEngine(){return *this;}CMainGameComponent& Get3DEngine(){return *this;}CMainGameComponent& GetPlayerManager(){return *this;}
    CMainGameComponent& GetMainPlayer(){return *this;}CThing* GetPControlledCreature(){return &hero;}
    void Enable3DSceneRendering(bool x){check(!x);++engineCalls;}
};
namespace NUISystem{enum {UI_EVENT_MOUSE_MOVEMENT=13};}
struct CComponent {int id;CComponent(int v=0):id(v){}void Initialise(){if(id==11)++initMouse;else {check(id==12);++initList;}}
    void ObserveEvent(int t){check(t==13&&!(visited&(1u<<id)));visited|=1u<<id;}
    void AddPositionChild(CComponent* c){check(id==7&&c->id==(frames?5:8));++frames;}
    void ChangeState(int s){check(s==5&&id==12);++changes;}
};
CComponent nodes[9],mouse(11);
namespace NUISystem{
struct CList:CComponent{CList():CComponent(12){}CComponent* FindChild(const char* name){
    const char* names[]={"SCROLL_LIST_UP","SCROLL_DESCRIPTION_UP","SCROLL_LIST_DOWN","SCROLL_DESCRIPTION_DOWN","PC_BACK_CLICKABLE","PC_DESCRIPTION_VIEWPORT","PC_CLOSE_CLICKABLE","PC_UI_MAP_FRAME","PC_TITLE_QUEST_SELECTION"};
    for(int i=0;i<9;++i)if(!std::strcmp(name,names[i]))return (i>=7||(f&(1u<<(i+3))))?nodes+i:0;
    check(false);return 0;
}}list;
struct CManager{
    static CManager* GetInstance(){static CManager g;return &g;}static void OnOpenMenus(){++menus;}
    void SetPlayerThing(CThing* p){check(p==(recorded?&parent:&hero));++recorded;}
    void SetQuestInventory(void*){++registered;}
    CComponent* CreateComponent(const char* n,bool global){check(!global);if(!std::strcmp(n,"UI_MOUSE_POINTER"))return &mouse;check(!std::strcmp(n,"PC_QUESTS_SELECTION_MENU"));return &list;}
    void AddObserver(CComponent* c){check(c->id==4||c->id==6);}
};
}
namespace NInventory{struct CTCInventoryBase{void OpenInventory(){++baseCalls;}};}
struct CTCInventoryQuests:NInventory::CTCInventoryBase{
    float AccumFadeTime;int PreviousScreenType,QuestCardCount,category;bool ActiveTestQuestMode,IsGuildValid;
    std::vector<int> AvailableQuests,DisplayQuests;std::vector<CComponent*> Components;
    void CaptureBackBufferToTexture(){++captured;}CThing& GetParentThing(){return parent;}
    bool IsInventoryScreen(){return screenQueries++==0?(f&1)!=0:(f&2)!=0;}
    int GetScreenType()const{return 11;}bool GetInventoryGuildValidity(){return (f&4)!=0;}
    void InitialiseQuestCardList(){}int GetSelectedCategoryIndex()const{return category;}
    void SetSelectedCategoryIndex(int i){++selectionSet;category=i;}
    CThing* GetBuildingThing(){return f&1024?&building:0;}
    void ConstructQuestListPC(int zero,const std::vector<CThing*>& quests,NUISystem::CList* list,int type,int offset){
        check(!zero&&!offset&&list==&NUISystem::list&&type==3&&AvailableQuests.empty()&&DisplayQuests.empty());unsigned j=0;
        if((f&1024)&&building.alive)for(int i=0;i<3;++i)if(cards[i].alive){check(j<quests.size()&&quests[j++]==cards+i);}
        check(j==quests.size());++built;
    }
    void OpenInventoryPC();
};
#define FABLE_MODEL_006224C0
#include "006224c0.cpp"
void run(unsigned bits,int variant){
    f=bits;visited=screenQueries=frames=menus=selected=baseCalls=captured=engineCalls=built=recorded=changes=initList=initMouse=registered=selectionSet=fades=0;
    for(int i=0;i<9;++i)nodes[i].id=i;building.alive=(variant&1)!=0;for(int i=0;i<3;++i)cards[i].alive=(bits&(1u<<(i+4)))!=0;
    PSoundManager=(variant&2)?&sound:0;CTCInventoryQuests row;row.QuestCardCount=(variant>>2)%4;int initial=row.category=int(bits%6)-1;row.AccumFadeTime=5;
    row.ActiveTestQuestMode=!(bits&1);row.IsGuildValid=!(bits&4);row.AvailableQuests.push_back(1);row.DisplayQuests.push_back(2);
    row.OpenInventoryPC();bool entry=bits&1,exit=bits&2,execute=!exit;
    check(captured==1&&engineCalls==1&&baseCalls==1&&screenQueries==2&&row.AccumFadeTime==0&&row.ActiveTestQuestMode==entry&&row.PreviousScreenType==(entry?-1:7)&&row.IsGuildValid==((bits&4)!=0));
    check(menus==unsigned(!entry)&&selected==unsigned(entry)&&recorded==(entry?1U:2U)&&fades==(!entry&&PSoundManager?3U:0U));
    bool clamp=row.QuestCardCount>0&&initial>=row.QuestCardCount;check(selectionSet==unsigned(clamp)&&row.category==(clamp?row.QuestCardCount-1:initial));
    check(registered==unsigned(execute)&&built==unsigned(execute)&&initMouse==unsigned(execute)&&initList==unsigned(execute)&&changes==unsigned(execute)&&row.Components.size()==(execute?2U:0U));
    check(visited==(execute?((bits>>3)&(15|16|64)):0)&&frames==(execute?1+unsigned((bits&256)!=0):0));
    if(execute)check(row.Components[0]==&NUISystem::list&&row.Components[1]==&mouse);
}
}
int main(){for(unsigned b=0;b<2048;++b)for(int v=0;v<16;++v)QuestOpenTest::run(b,v);std::puts("32768 model-only cases\n006224c0_TEST PASS");return 0;}
#endif

#else
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <cwchar>
#include "engine/NUISystem_EActionType.h"
template<class T> static T& offset(void* p,unsigned n){return *reinterpret_cast<T*>(static_cast<char*>(p)+n);}
struct Narrow {const char* text;unsigned length,capacity,refs;char store[128];};
struct Wide {wchar_t* text;wchar_t* end;wchar_t* limit;unsigned refs;wchar_t store[140];};
static Narrow narrowPool[512];static Wide widePool[768];static unsigned narrows,wides;
static Narrow* narrow(const char* s){unsigned i=0;for(;i<narrows;++i)if(!strcmp(s,narrowPool[i].text))return narrowPool+i;assert(narrows<512&&strlen(s)<128);Narrow* n=narrowPool+narrows++;strcpy(n->store,s);n->text=n->store;n->length=strlen(s);n->capacity=n->length+1;n->refs=1;return n;}
static Wide* wide(const wchar_t* s){for(unsigned i=0;i<wides;++i)if(!wcscmp(s,widePool[i].text))return widePool+i;assert(wides<768&&wcslen(s)<140);Wide* w=widePool+wides++;wcscpy(w->store,s);w->text=w->store;w->end=w->text+wcslen(s);w->limit=w->end+1;w->refs=1;return w;}
static bool fixtureServices();
class CCharString {public:Narrow* b;CCharString(const char*,long=-1);CCharString(const CCharString&);~CCharString();bool operator!=(const char*)const;CCharString GetAsUpperCase()const;const char* str()const{return b?b->text:"";}};
inline CCharString::CCharString(const char* s,long n):b(narrow(s?s:"")){assert(n==-1);}
inline CCharString::CCharString(const CCharString& s):b(s.b){}
inline CCharString::~CCharString(){}
inline bool CCharString::operator!=(const char* p)const{return strcmp(str(),p)!=0;}
inline CCharString __fastcall operator+(const CCharString& a,const char* b){char tmp[128];sprintf(tmp,"%s%s",a.str(),b);return CCharString(tmp);}
inline CCharString __fastcall operator+(const char* a,const CCharString& b){char tmp[128];sprintf(tmp,"%s%s",a,b.str());return CCharString(tmp);}
inline CCharString __fastcall GFIntToCharString(long n){char tmp[32];sprintf(tmp,"%ld",n);return CCharString(tmp);}
class CWideString {public:Wide* b;CWideString();CWideString(const wchar_t*);long GetLength()const;void __cdecl Sprintf(const wchar_t*,...);CWideString(const CWideString&);~CWideString();const CWideString& operator=(const CWideString&);const CWideString& operator+=(const CWideString&);const CWideString& operator+=(const wchar_t*);const wchar_t* str()const{return b?b->text:L"";}};
inline CWideString::CWideString():b(wide(L"")){}
inline CWideString::CWideString(const CWideString& s):b(s.b){}
inline CWideString::~CWideString(){}
inline const CWideString& CWideString::operator=(const CWideString& s){b=s.b;return *this;}
inline const CWideString& CWideString::operator+=(const wchar_t* p){wchar_t buffer[140];wcscpy(buffer,str());wcscat(buffer,p);b=wide(buffer);return *this;}
inline const CWideString& CWideString::operator+=(const CWideString& s){return *this+=s.str();}
namespace NUISystem {class CComponent{};class CList{};class CViewport{};}
namespace std {
template<class T>class allocator{};template<class T>struct less{};template<class A,class B>struct pair{A first;B second;~pair(){}};
template<class T,class A=allocator<T> >class vector{public:T* first;T* last;T* cap;T* erase(T*,T*);};
template<class T>struct _Select1st{};template<class T>struct _Nonconst_traits{};
struct _Rb_tree_node_base{unsigned color;_Rb_tree_node_base* up,*left,*right;};
template<class V>struct Node:_Rb_tree_node_base{V value;Node(const V& v):value(v){}};
template<class V,class T>struct _Rb_tree_iterator{_Rb_tree_node_base* n;_Rb_tree_iterator(_Rb_tree_node_base* n=0):n(n){}_Rb_tree_iterator(const _Rb_tree_iterator& x):n(x.n){}};
static _Rb_tree_node_base* makeHeader(){_Rb_tree_node_base* h=new _Rb_tree_node_base;h->up=0;h->left=h->right=h;h->color=0;return h;}
template<class V>static void clearNodes(_Rb_tree_node_base* n){if(n){clearNodes<V>(n->left);clearNodes<V>(n->right);delete (Node<V>*)n;}}
template<class K,class V,class G,class C,class A>class _Rb_tree{public:_Rb_tree_node_base* header;unsigned size,flags;typedef _Rb_tree_iterator<V,_Nonconst_traits<V> > It;
 It insert_unique(It,const V&);
};
template<class K,class V,class G,class C,class A>_Rb_tree_iterator<V,_Nonconst_traits<V> > _Rb_tree<K,V,G,C,A>::insert_unique(It hint,const V& value){
 _Rb_tree_node_base* p=header;_Rb_tree_node_base** child=&header->up;
 while(*child){p=*child;K k=((Node<V>*)p)->value.first;if(k==value.first)return It(p);child=value.first<k?&p->left:&p->right;}
 Node<V>* n=new Node<V>(value);n->up=p;n->left=n->right=0;n->color=1;*child=n;
 if(!size)header->left=header->right=n;
 else {if(value.first<((Node<V>*)header->left)->value.first)header->left=n;if(((Node<V>*)header->right)->value.first<value.first)header->right=n;}
 ++size;return It(n);
}
template<class K,class V,class C=less<K>,class A=allocator<pair<const K,V> > >class map {
 public:typedef pair<const K,V> Value;typedef _Rb_tree<K,Value,_Select1st<Value>,C,A> Tree;Tree tree;
 map(){tree.header=makeHeader();tree.flags=tree.size=0;}
 map(const map& o){tree.header=makeHeader();tree.flags=tree.size=0;copyNodes(o.tree.header->up);}
 void copyNodes(_Rb_tree_node_base* n){if(n){Node<Value>* t=(Node<Value>*)n;put(t->value.first,t->value.second);copyNodes(n->left);copyNodes(n->right);}}
 ~map(){clearNodes<Value>(tree.header->up);delete tree.header;}
 void put(K k,V v){Value p={k,v};tree.insert_unique(typename Tree::It(tree.header),p);}
};
}
#include <new>
#include <cstdarg>
#include <cctype>
inline CWideString::CWideString(const wchar_t* s):b(wide(s)){}
inline long CWideString::GetLength()const{return wcslen(str());}
inline void __cdecl CWideString::Sprintf(const wchar_t* fmt,...){wchar_t buffer[140];va_list args;va_start(args,fmt);vswprintf(buffer,fmt,args);va_end(args);b=wide(buffer);}
inline CCharString CCharString::GetAsUpperCase()const{char b[128];strcpy(b,str());for(unsigned i=0;b[i];++i)b[i]=char(toupper(b[i]));return CCharString(b);}
inline CWideString __fastcall operator+(const CWideString& a,const CWideString& b){CWideString c(a);c+=b;return c;}
inline CWideString __fastcall operator+(const CWideString& a,const wchar_t* b){CWideString c(a);c+=b;return c;}
inline CWideString __fastcall operator+(const wchar_t* a,const CWideString& b){CWideString c(a);c+=b;return c;}
using namespace NUISystem;struct Blob{unsigned words[256];};
#ifndef FABLE_TEST_LINK_REAL_QUEST_ACTION
namespace NUISystem {
struct FixtureActionParam {
    virtual ~FixtureActionParam() {}
    long type;
};
struct FixtureActionNode {FixtureActionNode* next;FixtureActionNode* previous;FixtureActionParam* param;};
class CAction {
public:
    long actionType;
    FixtureActionNode* uiParams;
    FixtureActionNode* thingParams;
    bool valid;
    inline ~CAction();
};
static void freeFixtureActionList(FixtureActionNode* head) {
    FixtureActionNode* cur=head->next;
    while(cur!=head){FixtureActionNode* next=cur->next;free(cur);cur=next;}
    free(head);
}
inline CAction::~CAction(){
    for(FixtureActionNode* node=uiParams->next;node!=uiParams;node=node->next){
        if(node->param->type!=1)delete node->param;
    }
    freeFixtureActionList(thingParams);freeFixtureActionList(uiParams);
}
}
static void exerciseEmptyQuestAction(){
    NUISystem::CAction action;
    NUISystem::FixtureActionNode* ui=static_cast<NUISystem::FixtureActionNode*>(malloc(sizeof(*ui)));
    NUISystem::FixtureActionNode* things=static_cast<NUISystem::FixtureActionNode*>(malloc(sizeof(*things)));
    ui->next=ui->previous=ui;things->next=things->previous=things;
    action.uiParams=ui;action.thingParams=things;
}
#endif

static unsigned seed;static bool bit(unsigned n){return (seed&(1u<<n))!=0;}
template<class T>class CCountedPointer{public:T* data;void* info;};
template<class T>class CDefPointer{public:T* data;CDefPointer(T* p=0):data(p){}CDefPointer(const CDefPointer& p):data(p.data){}~CDefPointer(){}};
template<class T>class CTBaseSingletonNoDefaultAlloc{private:static CCountedPointer<T> PClass;public:static void install(T* p){PClass.data=p;}};
template<class T>CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
class CPlayerGui;class CQuestManager;template class CTBaseSingletonNoDefaultAlloc<CQuestManager>;template class CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
class C2DVector{public:float x,y;C2DVector(float a=0,float b=0):x(a),y(b){}};
// A copied world-map region owns a fresh empty region-exit map and a counted
// definition reference. The actual 0051A110 destructor must release both.
static unsigned regionCopies,regionDefinition[2]={0,1};
class CRegion {
public:
    unsigned record[22];
    const C2DVector GetWorldMapOffset()const;
    CRegion(const CRegion&);
    ~CRegion();
};
#ifndef FABLE_TEST_REAL_REGION
inline CRegion::CRegion(const CRegion& other) {
    assert(sizeof *this==0x58);
    memcpy(record,other.record,sizeof record);
    assert(record[21]==1 && record[9]==(unsigned)regionDefinition);
    ++regionDefinition[1];
    std::_Rb_tree_node_base* head=(std::_Rb_tree_node_base*)malloc(sizeof(std::_Rb_tree_node_base));
    assert(head);
    head->color=0;
    head->up=0;
    head->left=head->right=head;
    record[14]=(unsigned)head;
}
#endif
class CWorldMap{public:long GetLoadedRegion()const;long GetRegionNumberFromName(const CCharString&)const;CRegion& GetRegion(long);const CRegion& GetRegion(long)const;};
class CWorld{};class CBaseObject{};
class CBaseIntelligentPointer {public:CBaseObject* item;CBaseIntelligentPointer();virtual ~CBaseIntelligentPointer();CBaseObject* GetPItem()const;void SetPItem(CBaseObject*);};
template<class T>class CIntelligentPointer:public CBaseIntelligentPointer{};class CThing{};class CThingPlayerCreature{};
inline CBaseIntelligentPointer::CBaseIntelligentPointer():item(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline CBaseObject* CBaseIntelligentPointer::GetPItem()const{return item;}inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){item=p;}
namespace std{
template<class K,class C=less<K>,class A=allocator<K> >class set{};
template<> inline CIntelligentPointer<CThing>* vector<CIntelligentPointer<CThing> >::erase(CIntelligentPointer<CThing>* a,CIntelligentPointer<CThing>* b){assert(a>=first&&b<=last&&a<=b);CIntelligentPointer<CThing>* write=a;for(CIntelligentPointer<CThing>* read=b;read!=last;++read,++write)write->item=read->item;for(read=write;read!=last;++read)read->~CIntelligentPointer<CThing>();last=write;return a;}
template<class T>class _Rb_global{public:static void __cdecl _Rebalance(_Rb_tree_node_base*,_Rb_tree_node_base*&);};
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x,_Rb_tree_node_base*& root){assert(x&&root);x->color=1;}
void* __fastcall __copy_trivial(const void* first,const void* last,void* dest){size_t bytes=(const char*)last-(const char*)first;memmove(dest,first,bytes);return (char*)dest+bytes;}
}
class CResource{public:virtual ~CResource();virtual bool CanAbortResourceLoad(long)const;virtual unsigned long GetDebugMemoryInUse()const;virtual unsigned long GetUnloadableMemory()const;virtual bool IsResourceLoaded()const;virtual void OnResourceLoadAborted();virtual void OnResourceLoaded();virtual void ResetDebugMemoryInUse();virtual bool UnloadResource();};
inline CResource::~CResource(){}inline bool CResource::CanAbortResourceLoad(long)const{return true;}inline unsigned long CResource::GetDebugMemoryInUse()const{return 0;}inline unsigned long CResource::GetUnloadableMemory()const{return 0;}inline bool CResource::IsResourceLoaded()const{return true;}inline void CResource::OnResourceLoadAborted(){}inline void CResource::OnResourceLoaded(){}inline void CResource::ResetDebugMemoryInUse(){}inline bool CResource::UnloadResource(){return true;}
static unsigned unexpectedDeleteCalls;
class CIVCountedPointeeBase{public:virtual void Delete()const;};inline void CIVCountedPointeeBase::Delete()const{++unexpectedDeleteCalls;}
class CDefStringTable{public:CCharString GetString(long)const;};CDefStringTable GDefStringTable;inline CCharString CDefStringTable::GetString(long)const{return CCharString("region");}
class CBankFile{public:unsigned long FindIndexBySymbol(const CCharString&)const;};
class CDefClassBase{};class CDefinitionManager{public:long GetGlobalIndexFromClassIndex(const CCharString&,long)const;CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager{public:static CGameDefinitionManager& __fastcall Get();};
namespace NGameText{class CDataBank{public:const CWideString GetTextBySymbol(const CCharString&)const;};}
class CMainGameComponent{protected:static CMainGameComponent* PMainGameComponent;};
class CPlayer{public:CThingPlayerCreature* GetPControlledCreature()const;};class CPlayerManager{public:CPlayer& GetMainPlayer();};
namespace NHeroInformationScreens{enum EScreenType{Zero};class CBase{};class CManager{public:const CBase* GetCurrentScreen();void SelectScreenOfType(EScreenType);};}
class CPlayerGui{public:NHeroInformationScreens::CManager* GetPHeroInfoScreensManager()const;};
class CASoundManager{};CASoundManager* PSoundManager;
class CTCBase{friend bool ::fixtureServices();protected:const CWorld& PeekWorld()const;};
namespace NInventory{class CTCInventoryBase{public:CThing* GetBuildingThing()const;void CaptureBackBufferToTexture();virtual void OpenInventory();long GetSelectedCategoryIndex()const;void SetSelectedCategoryIndex(long);unsigned long GetMiniMapGraphic(CRegion&)const;};}
class CTCHeroCentre{public:bool GetQuestCards(std::vector<CIntelligentPointer<CThing> >&)const;};
class CTCQuestCard{public:CWideString GetQuestName()const;CWideString GetQuestObjective()const;CWideString GetQuestSummary()const;CCharString GetRegionName()const;bool IsCore()const;bool IsOptional()const;};
class CTCInventoryQuests{public:virtual void OpenInventoryPC();void InitialiseQuestCardList();};class CQuestManager{public:bool IsActiveQuestStartedInRegion(const CCharString&)const;};
class CTCInventoryMap{public:void CreateMapMarkers(CComponent*,std::vector<CRegion>&);void CreateMiniMapMarkers(CComponent*,CRegion&);void GetRegionsToDisplay(std::set<long>&);};
namespace NUISystem{
class CUIScreenUnitConverter{private:static float BackBufferWidth,BackBufferHeight,DefaultBackBufferWidth,DefaultBackBufferHeight;static bool IsUsingRelativeCoords;public:static void mode(bool r){IsUsingRelativeCoords=r;}};
float CUIScreenUnitConverter::BackBufferWidth=1024,CUIScreenUnitConverter::BackBufferHeight=768,CUIScreenUnitConverter::DefaultBackBufferWidth=640,CUIScreenUnitConverter::DefaultBackBufferHeight=480;bool CUIScreenUnitConverter::IsUsingRelativeCoords;
class CUIStateDef{public:unsigned words[31];CUIStateDef();CUIStateDef(const CUIStateDef&);};class CUIState{public:unsigned words[9];CUIState(const CUIState&);CUIState(const CUIStateDef&);};
CUIStateDef::CUIStateDef(){memset(words,0,sizeof words);}CUIStateDef::CUIStateDef(const CUIStateDef& d){memcpy(words,d.words,sizeof words);}
CUIState::CUIState(const CUIState& v){memcpy(words,v.words,sizeof words);}CUIState::CUIState(const CUIStateDef& d){words[0]=d.words[0x40/4];words[1]=d.words[0x44/4];words[2]=d.words[0x48/4];words[3]=d.words[0x4c/4];words[4]=d.words[0x50/4];words[5]=d.words[0x54/4];words[6]=0xffffffff;words[7]=d.words[0x68/4];words[8]=0;assert(words[0]==0x67&&words[1]==3&&*(float*)(words+7)==0.5f);}
class CManager{public:static CManager* __fastcall GetInstance();static void __fastcall OnOpenMenus();C2DVector GetUIScale()const;
 CComponent* CreateComponent(const CCharString&,bool);CComponent* CreateMenuEntryComponent(const CWideString&,float,float,const CCharString&,float,const CCharString,float,CCharString);};
}
static Blob inv,parent,game,display,engine,ui,hero,heroStats,building,centre,screen,sound,misc,questThings[3],questCards[3],questDefs[3],world,worldMap,region,textbank,gfx,invMap;
static CPlayerManager players;static CPlayer player;static CGameDefinitionManager mgr;static CPlayerGui gui;static CQuestManager questMgr;static NHeroInformationScreens::CManager info;
static unsigned captured,opened,baseOpened,selectedScreens,setCategories,assigned,screenQueries,sounds,rendered,observed,registered,loaded,getCardsCount,markers,miniMarkers,seenStates;
static unsigned engineVT[80],soundVT[48],uiVT[64],worldVT[64],primaryVT[55],screenVT[5],typeTable[60];static long cardCount,category;static bool firstScreen,secondScreen;
CMainGameComponent* CMainGameComponent::PMainGameComponent=(CMainGameComponent*)&game;inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get(){return mgr;}
inline long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& s,long n)const{assert(!strcmp(s.str(),"UI_MISC_THINGS_DEF")&&n==1);return 7;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)const{assert(n==7);++misc.words[1];return (CDefClassBase*)&misc;}
inline const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString& s)const{wchar_t buf[140];swprintf(buf,L"%S",s.str());return CWideString(buf);}
inline CPlayer& CPlayerManager::GetMainPlayer(){assert(this==&players);return player;}inline CThingPlayerCreature* CPlayer::GetPControlledCreature()const{assert(this==&player);return (CThingPlayerCreature*)&hero;}
inline NHeroInformationScreens::CManager* CPlayerGui::GetPHeroInfoScreensManager()const{assert(this==&gui);return &info;}
inline const NHeroInformationScreens::CBase* NHeroInformationScreens::CManager::GetCurrentScreen(){return (CBase*)&screen;}
inline void NHeroInformationScreens::CManager::SelectScreenOfType(EScreenType t){assert(t==8);++selectedScreens;}
inline const CWorld& CTCBase::PeekWorld()const{return *(CWorld*)&world;}
inline CThing* NInventory::CTCInventoryBase::GetBuildingThing()const{return bit(1)?(CThing*)&building:0;}
void NInventory::CTCInventoryBase::CaptureBackBufferToTexture(){++captured;}inline void NInventory::CTCInventoryBase::OpenInventory(){++baseOpened;}
inline long NInventory::CTCInventoryBase::GetSelectedCategoryIndex()const{return category;}void NInventory::CTCInventoryBase::SetSelectedCategoryIndex(long n){assert(n==cardCount-1);++setCategories;}
inline unsigned long NInventory::CTCInventoryBase::GetMiniMapGraphic(CRegion& r)const{assert(&r==(CRegion*)&region);return 37;}
inline bool CTCHeroCentre::GetQuestCards(std::vector<CIntelligentPointer<CThing> >& v)const{assert(this==(CTCHeroCentre*)&centre);++getCardsCount;if(!bit(2))return true;
 v.first=(CIntelligentPointer<CThing>*)::operator new(3*sizeof(*v.first));v.last=v.cap=v.first+3;
 for(unsigned i=0;i<3;++i){new(v.first+i) CIntelligentPointer<CThing>;v.first[i].item=i?(CBaseObject*)(questThings+i):0;}return true;}
inline CWideString CTCQuestCard::GetQuestName()const{return CWideString(L"Quest");}inline CWideString CTCQuestCard::GetQuestObjective()const{return CWideString(L"Objective");}inline CWideString CTCQuestCard::GetQuestSummary()const{return CWideString(L"Summary");}
inline CCharString CTCQuestCard::GetRegionName()const{return CCharString("region");}bool CTCQuestCard::IsCore()const{return bit(5);}inline bool CTCQuestCard::IsOptional()const{return bit(7);}
inline void CTCInventoryQuests::InitialiseQuestCardList(){offset<long>(&inv,0x150)=cardCount;}
inline bool CQuestManager::IsActiveQuestStartedInRegion(const CCharString& s)const{assert(!strcmp(s.str(),"region"));return bit(7);}
inline long CWorldMap::GetLoadedRegion()const{return 2;}inline long CWorldMap::GetRegionNumberFromName(const CCharString& n)const{assert(!strcmp(n.str(),"region"));return bit(12)?1:0;}
inline CRegion& CWorldMap::GetRegion(long n){assert(n==1||n==2);return *(CRegion*)&region;}inline const CRegion& CWorldMap::GetRegion(long n)const{assert(n==1||n==2);return *(CRegion*)&region;}
inline const C2DVector CRegion::GetWorldMapOffset()const{return C2DVector(8,10);}
inline void CTCInventoryMap::CreateMapMarkers(CComponent* p,std::vector<CRegion>& selected) {
    assert(p);
    if (selected.first!=selected.last) {
        assert(bit(12) && selected.last==selected.first+1);
        assert(selected.first->record[21]==1);
        assert(selected.first->record[14]!=offset<unsigned>(&region,0x38));
        assert(regionDefinition[1]==2);
        ++regionCopies;
    }
    ++markers;
}
inline void CTCInventoryMap::CreateMiniMapMarkers(CComponent* p,CRegion& r){assert(p&&&r==(CRegion*)&region);++miniMarkers;}
inline void CTCInventoryMap::GetRegionsToDisplay(std::set<long>&){}
inline unsigned long CBankFile::FindIndexBySymbol(const CCharString& s)const{return !strcmp(s.str(),"HUD_ORB_QUEST_CORE")?5:6;}
inline CManager* __fastcall CManager::GetInstance(){return (CManager*)&ui;}inline void __fastcall CManager::OnOpenMenus(){++opened;}inline C2DVector CManager::GetUIScale()const{return C2DVector(1.5f,2.0f);}
struct Part{unsigned* vt;unsigned* observer;unsigned observerState[4];unsigned* parameterTable;unsigned parameterType;const char* name;CWideString text;std::vector<CCountedPointer<CComponent> > children;CCountedPointer<CComponent> slots[36];};
static unsigned base[172],listV[172],mapV[172],viewV[172],spriteV[172],descV[172],observeV[4];
static Part pieces[240],*menu,*mouse,*frame,*viewport,*controls[9],*mapPart;
static unsigned used,placements,offsetCalls,defaultCalls,inits,changes,zoomCount,entryCount,descriptionLines;static long listCount,defaultIndex;
static const char* controlNames[]={"SCROLL_LIST_UP","SCROLL_DESCRIPTION_UP","SCROLL_LIST_DOWN","SCROLL_DESCRIPTION_DOWN","PC_UI_MAP_FRAME","PC_TITLE_QUEST_SELECTION","PC_DESCRIPTION_VIEWPORT","PC_BACK_CLICKABLE","PC_CLOSE_CLICKABLE"};
static Part* create(const char* key,unsigned* vt=base){assert(used<240);Part* p=pieces+used++;p->vt=vt;p->observer=observeV;p->parameterTable=0;p->parameterType=1;assert(reinterpret_cast<char*>(&p->parameterType)-reinterpret_cast<char*>(p)==0x1c);p->name=narrow(key)->text;p->text=CWideString(L"");p->children.first=p->children.last=p->slots;p->children.cap=p->slots+36;return p;}
static unsigned statesMem[3];static unsigned actionCount,unavailable;
struct Interface{
 virtual CComponent* find(CCharString s){Part* p=(Part*)this;const char* k=s.str();
  if(!strcmp(k,"PC_UI_FRAME_QUESTS"))return (CComponent*)frame;
  for(unsigned i=0;i<9;++i)if(!strcmp(k,controlNames[i])){if(i==4||i==5||i==6&&bit(11)||bit(i))return (CComponent*)controls[i];return 0;}assert(false);return 0;}
 virtual void init(){assert((Part*)this==menu||(Part*)this==mouse);++inits;}
 virtual void state(unsigned x){assert((Part*)this==menu&&x==5);++changes;}
 virtual void position(CComponent* p){assert((Part*)this==frame&&p);++placements;}
 virtual void child(CCountedPointer<CComponent>& p){assert(p.data&&p.info);Part* self=(Part*)this;assert(self->children.last<self->children.cap);*self->children.last++=p;}
 virtual void fake(CComponent* p){assert(p);}
 virtual void offsets(unsigned n){++offsetCalls;if((Part*)this==menu)listCount=n;}
 virtual void def(long n){++defaultCalls;if((Part*)this==menu)defaultIndex=n;}
 virtual void zoom(C2DVector& z){assert((Part*)this==mapPart);++zoomCount;}
 virtual void* destroy(unsigned x){assert(x==1);return this;}
 virtual int type(){return 0;}
 virtual void graphic(unsigned n){assert(n==5||n==6||n==37);}
 virtual void action(CCountedPointer<void>& a){assert(a.data&&a.info);++actionCount;}
 virtual void setText(const CWideString& s,bool a,bool b){assert(a&&b);((Part*)this)->text=s;}
 virtual void addLine(const CWideString& s,unsigned color,CCharString icon,long x){assert(s.str()&&x==0);++descriptionLines;}
 virtual void disabled(){++unavailable;}
 virtual std::vector<CCountedPointer<CComponent> >& getChildren(){return ((Part*)this)->children;}
 virtual void remove(unsigned n){Part* p=(Part*)this;assert(n+1==unsigned(p->children.last-p->children.first));--p->children.last;}
 virtual void* getStates(){assert((Part*)this==mapPart);++seenStates;return statesMem;}
 virtual const CWideString& getText(){return ((Part*)this)->text;}
};static Interface impl;
inline CComponent* CManager::CreateComponent(const CCharString& s,bool b){assert(!b);const char* key=s.str();if(!strcmp(key,"UI_MOUSE_POINTER"))return (CComponent*)mouse;if(!strcmp(key,"PC_QUESTS_SELECTION_MENU"))return (CComponent*)menu;
 if(!strcmp(key,"PC_WORLD_MAP"))return (CComponent*)(mapPart=create(key,mapV));if(!strcmp(key,"PC_SUB_LIST"))return (CComponent*)create(key,listV);
 if(!strcmp(key,"PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT")||!strcmp(key,"PC_DESCRIPTION_VIEWPORT"))return (CComponent*)create(key,viewV);
 return (CComponent*)create(key,strstr(key,"SPRITE")||strstr(key,"ICON")?spriteV:strstr(key,"DESCRIPTION")?descV:base);}
inline CComponent* CManager::CreateMenuEntryComponent(const CWideString& text,float a,float b,const CCharString& skin,float c,const CCharString blank,float d,CCharString button){assert(a==0&&b==1&&c==0&&d==0&&!strcmp(button.str(),"PC_BUTTON_BASTARD"));Part* p=create(skin.str());p->text=text;++entryCount;return (CComponent*)p;}
static void __fastcall render(void*,void*,bool b){assert(!b);++rendered;}
static void __fastcall fade(void*,void*,unsigned m,float g,float t){unsigned checks[]={16,64,128};assert(m==checks[sounds]&&!g&&t==500);++sounds;}
static int __fastcall screenType(void* p,void*){return p==&screen?3:8;}
static bool __fastcall inventoryScreen(void* p,void*){return screenQueries++?secondScreen:firstScreen;}
static bool __fastcall validGuild(void*,void*){return bit(4);}
static void __fastcall setPlayer(void*,void*,Blob* p){assert(p==(assigned?&parent:&hero));++assigned;}
static void __fastcall setInv(void*,void*,Blob* p){assert(p==&inv);++loaded;}
static void __fastcall observe(void* self,void*,int e){assert(e==25);for(unsigned i=0;i<9;++i)if(self==&controls[i]->observer){observed|=1u<<i;return;}assert(false);}
static void __fastcall reg(void*,void*,void* p){for(unsigned i=7;i<9;++i)if(p==&controls[i]->observer){registered|=1u<<i;return;}assert(false);}
static void* __fastcall worldMapRef(void*,void*){return &worldMap;}
static void start(){
 unsigned* v=*(unsigned**)&impl;base[0]=v[9];base[3]=v[0];base[43]=v[1];base[48]=v[2];base[53]=v[16];base[59]=base[60]=v[4];base[64]=v[17];base[65]=v[10];base[66]=base[68]=v[12];base[82]=v[18];base[92]=v[15];base[124]=v[3];base[142]=v[19];base[144]=v[13];
 memcpy(listV,base,sizeof base);listV[145]=listV[152]=v[4];listV[156]=v[6];listV[157]=listV[158]=v[7];
 memcpy(mapV,base,sizeof base);mapV[143]=mapV[144]=mapV[145]=v[8];memcpy(viewV,base,sizeof base);viewV[142]=v[5];memcpy(spriteV,base,sizeof base);spriteV[145]=v[11];memcpy(descV,base,sizeof base);descV[142]=v[14];
 engineVT[76]=(unsigned)&render;uiVT[26]=(unsigned)&setPlayer;uiVT[17]=(unsigned)&setInv;uiVT[2]=(unsigned)&reg;observeV[3]=(unsigned)&observe;soundVT[46]=(unsigned)&fade;screenVT[3]=(unsigned)&inventoryScreen;screenVT[2]=(unsigned)&screenType;primaryVT[49]=(unsigned)&validGuild;worldVT[12]=worldVT[13]=(unsigned)&worldMapRef;
 CTBaseSingletonNoDefaultAlloc<CPlayerGui>::install(&gui);CTBaseSingletonNoDefaultAlloc<CQuestManager>::install(&questMgr);
}
struct Component{int id;Blob* data;};
static void comps(Blob& thing,Component* entries,unsigned count){std::vector<Component>& v=offset<std::vector<Component> >(&thing,0x44);v.first=entries;v.last=v.cap=entries+count;for(unsigned i=0;i<count;++i)thing.words[8+entries[i].id/32]|=1u<<(entries[i].id%32);}
static void freeTree(std::_Rb_tree_node_base* n){if(n){freeTree(n->left);freeTree(n->right);::operator delete(n);}}
static void scenario(unsigned state){
 seed=state;captured=opened=baseOpened=selectedScreens=setCategories=assigned=screenQueries=sounds=rendered=observed=registered=loaded=getCardsCount=markers=miniMarkers=seenStates=0;
 used=placements=offsetCalls=defaultCalls=inits=changes=zoomCount=entryCount=descriptionLines=actionCount=unavailable=0;listCount=defaultIndex=-1;menu=create("PC_QUESTS_SELECTION_MENU",listV);mouse=create("UI_MOUSE_POINTER");
 for(unsigned i=0;i<9;++i)controls[i]=create(controlNames[i],i==6?viewV:base);frame=controls[4];viewport=controls[6];
 firstScreen=bit(0);secondScreen=bit(9);cardCount=(seed/3)%4;category=(seed/11)%6-1;
 memset(&inv,0,sizeof inv);memset(&parent,0,sizeof parent);memset(questThings,0,sizeof questThings);
 inv.words[0]=(unsigned)primaryVT;offset<unsigned*>(&inv,0x130)=screenVT;screen.words[0]=(unsigned)screenVT;offset<Blob*>(&inv,4)=&parent;
 offset<Blob*>(&game,0x28)=&display;offset<Blob*>(&display,0x2c)=&engine;engine.words[0]=(unsigned)engineVT;offset<Blob*>(&game,0x14)=&textbank;offset<CPlayerManager*>(&game,0x1c)=&players;offset<Blob*>(&game,0x24)=&world;
 ui.words[0]=(unsigned)uiVT;ui.words[4]=(unsigned)&gfx;world.words[0]=(unsigned)worldVT;sound.words[0]=(unsigned)soundVT;PSoundManager=bit(5)?(CASoundManager*)&sound:0;
 Component parentComps[]={{4,&heroStats},{27,&invMap}},buildComps[]={{106,&centre}},cardComps[3];comps(parent,parentComps,bit(10)||bit(11)?2:1);comps(building,buildComps,1);offset<unsigned char>(&building,0x91)=bit(3);
 std::Node<std::pair<const int,long> >* prereqs[3]={0};
 for(i=0;i<3;++i){cardComps[i].id=108;cardComps[i].data=questCards+i;if(bit(11))comps(questThings[i],cardComps+i,1);offset<unsigned char>(questThings+i,0x91)=i==1&&bit(4);offset<Blob*>(questCards+i,0xc)=questDefs+i;questDefs[i].words[1]=1;offset<std::_Rb_tree_node_base*>(questDefs+i,0x5c)=std::makeHeader();std::_Rb_tree_node_base* h=offset<std::_Rb_tree_node_base*>(questDefs+i,0x5c);offset<unsigned>(questDefs+i,0x60)=0;
 if(bit(5)){std::pair<const int,long> row={0,13};prereqs[i]=new std::Node<std::pair<const int,long> >(row);prereqs[i]->left=prereqs[i]->right=0;prereqs[i]->up=h;h->up=h->left=h->right=prereqs[i];offset<unsigned>(questDefs+i,0x60)=1;}
 offset<long>(&heroStats,0x70)=bit(6)?15:2;offset<unsigned char>(questDefs+i,0x59)=bit(6);offset<long>(questDefs+i,0x68)=(seed/5+i)%3;}
 std::_Rb_tree_node_base* head=std::makeHeader();offset<std::_Rb_tree_node_base*>(&inv,0x16c)=head;std::_Rb_tree_node_base* stateHead=std::makeHeader();statesMem[0]=(unsigned)stateHead;statesMem[1]=statesMem[2]=0;
 std::_Rb_tree_node_base regionHead={0,0,0,0};
 regionHead.left=regionHead.right=&regionHead;
 offset<unsigned*>(&region,0x24)=regionDefinition;
 offset<std::_Rb_tree_node_base*>(&region,0x38)=&regionHead;
 offset<unsigned>(&region,0x54)=1;
 misc.words[1]=1;CUIScreenUnitConverter::mode(bit(6));offset<float>(&inv,0x184)=8.0f;
 ((CTCInventoryQuests*)&inv)->CTCInventoryQuests::OpenInventoryPC();
 assert(captured==1&&rendered==1&&baseOpened==1&&screenQueries==2&&opened==unsigned(!firstScreen)&&selectedScreens==unsigned(firstScreen)&&sounds==3*unsigned(!firstScreen&&bit(5)));
 assert(assigned==2-unsigned(firstScreen)&&setCategories==unsigned(cardCount>0&&category>cardCount-1)&&offset<bool>(&inv,0x14c)==bit(4)&&offset<bool>(&inv,0x157)==firstScreen&&offset<long>(&inv,0x168)==(firstScreen?-1:3)&&offset<float>(&inv,0x184)==0);
 unsigned expectedN=bit(1)&&!bit(3)&&bit(2)?2-unsigned(bit(4)):0;
 std::vector<CComponent*>& history=offset<std::vector<CComponent*> >(&inv,0xc);assert(history.last-history.first==2*int(!secondScreen));if(!secondScreen){assert(history.first[0]==(CComponent*)menu&&history.first[1]==(CComponent*)mouse);assert(registered==(seed&0x180)&&observed==(seed&0x18f)&&listCount==long(expectedN)&&defaultIndex==0&&zoomCount==3);assert(getCardsCount==unsigned(bit(1)&&!bit(3)));}assert(inits==2*unsigned(!secondScreen)&&changes==unsigned(!secondScreen)&&misc.words[1]==1);
 for(i=0;i<3;++i){delete prereqs[i];delete offset<std::_Rb_tree_node_base*>(questDefs+i,0x5c);}
 unsigned realCards=(!secondScreen&&bit(11))?expectedN:0;assert(offset<unsigned>(&inv,0x170)==realCards&&statesMem[1]==realCards&&miniMarkers==realCards);
 bool blocked=(bit(5)&&!bit(6))||bit(7);assert(unavailable==(blocked?realCards:0));assert(markers==unsigned(!secondScreen&&(bit(10)||bit(11))));
 assert(regionDefinition[1]==1);
 assert(descriptionLines>=4*realCards);for(i=0;i<3;++i)assert(questDefs[i].words[1]==1);
 ::operator delete(history.first);freeTree(head->up);delete head;freeTree(stateHead->up);delete stateHead;
 std::vector<CIntelligentPointer<CThing> >& shown=offset<std::vector<CIntelligentPointer<CThing> > >(&inv,0x178);for(CIntelligentPointer<CThing>* p=shown.first;p!=shown.last;++p)p->~CIntelligentPointer<CThing>();::operator delete(shown.first);
}
template<class Function> static bool fixtureMember(Function member) { return member != 0; }
static bool fixtureServices() {
#ifndef FABLE_TEST_REAL_REGION
    offset<unsigned*>(&region,0x24)=regionDefinition;
    offset<unsigned>(&region,0x54)=1;
    {
        CRegion copied(*reinterpret_cast<CRegion*>(&region));
        assert(copied.record[21]==1 && regionDefinition[1]==2);
    }
    assert(regionDefinition[1]==1);
#endif
#ifndef FABLE_TEST_LINK_REAL_QUEST_ACTION
    exerciseEmptyQuestAction();
#endif
    reinterpret_cast<NInventory::CTCInventoryBase*>(&inv)->NInventory::CTCInventoryBase::OpenInventory();
    assert(baseOpened==1); baseOpened=0;
    CCharString cell("quest"),copy(cell);
    assert(!(copy.GetAsUpperCase()!="QUEST") && !(("new "+copy)!="new quest") && !((copy+" card")!="quest card") && !(GFIntToCharString(7)!="7"));
    CWideString label(L"Quest"),assigned(label),number;
    number.Sprintf(L"%d",7);
    assigned=label; assigned+=L" "; assigned+=number;
    assert(assigned.GetLength()==7 && !wcscmp((label+L" card").str(),L"Quest card") && !wcscmp((L"new "+label).str(),L"new Quest") && !wcscmp((label+number).str(),L"Quest7"));
    CBaseIntelligentPointer pointer; pointer.SetPItem(0); assert(!pointer.GetPItem());
    CIVCountedPointeeBase pointee; pointee.CIVCountedPointeeBase::Delete(); assert(unexpectedDeleteCalls==1); unexpectedDeleteCalls=0;
    CResource resource;assert(resource.CResource::CanAbortResourceLoad(0)&&resource.CResource::GetDebugMemoryInUse()==0&&resource.CResource::GetUnloadableMemory()==0&&resource.CResource::IsResourceLoaded()&&resource.CResource::UnloadResource());resource.CResource::OnResourceLoadAborted(); resource.CResource::OnResourceLoaded(); resource.CResource::ResetDebugMemoryInUse();
    std::_Rb_tree_node_base node={0,0,0,0};std::_Rb_tree_node_base* root=&node;
    std::_Rb_global<bool>::_Rebalance(&node,root);assert(node.color==1);
    CWorldMap map;const CWorldMap& constMap=map;
    assert(&map.GetRegion(1)==&constMap.GetRegion(2));
    return fixtureMember(&std::vector<CIntelligentPointer<CThing> >::erase) &&
           fixtureMember(&CWideString::GetLength) &&
           fixtureMember(&CWideString::Sprintf) &&
           fixtureMember(&CCharString::GetAsUpperCase) &&
           fixtureMember(&CBaseIntelligentPointer::GetPItem) &&
           fixtureMember(&CBaseIntelligentPointer::SetPItem) &&
           fixtureMember(&CResource::CanAbortResourceLoad) &&
           fixtureMember(&CResource::GetDebugMemoryInUse) &&
           fixtureMember(&CResource::GetUnloadableMemory) &&
           fixtureMember(&CResource::IsResourceLoaded) &&
           fixtureMember(&CResource::OnResourceLoadAborted) &&
           fixtureMember(&CResource::OnResourceLoaded) &&
           fixtureMember(&CResource::ResetDebugMemoryInUse) &&
           fixtureMember(&CResource::UnloadResource) &&
           fixtureMember(&CIVCountedPointeeBase::Delete) &&
           fixtureMember(&CDefStringTable::GetString) &&
           fixtureMember(&CGameDefinitionManager::Get) &&
           fixtureMember(&CDefinitionManager::GetGlobalIndexFromClassIndex) &&
           fixtureMember(&NGameText::CDataBank::GetTextBySymbol) &&
           fixtureMember(&CPlayerManager::GetMainPlayer) &&
           fixtureMember(&CPlayer::GetPControlledCreature) &&
           fixtureMember(&CPlayerGui::GetPHeroInfoScreensManager) &&
           fixtureMember(&NHeroInformationScreens::CManager::GetCurrentScreen) &&
           fixtureMember(&NHeroInformationScreens::CManager::SelectScreenOfType) &&
           fixtureMember(&CTCBase::PeekWorld) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetBuildingThing) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetMiniMapGraphic) &&
           fixtureMember(&NInventory::CTCInventoryBase::GetSelectedCategoryIndex) &&
           fixtureMember(&NInventory::CTCInventoryBase::OpenInventory) &&
           fixtureMember(&CTCHeroCentre::GetQuestCards) &&
           fixtureMember(&CTCQuestCard::GetQuestName) &&
           fixtureMember(&CTCQuestCard::GetQuestObjective) &&
           fixtureMember(&CTCQuestCard::GetQuestSummary) &&
           fixtureMember(&CTCQuestCard::GetRegionName) &&
           fixtureMember(&CTCQuestCard::IsOptional) &&
           fixtureMember(&CTCInventoryQuests::InitialiseQuestCardList) &&
           fixtureMember(&CQuestManager::IsActiveQuestStartedInRegion) &&
           fixtureMember(&CWorldMap::GetLoadedRegion) &&
           fixtureMember(&CWorldMap::GetRegionNumberFromName) &&
           fixtureMember(&CRegion::GetWorldMapOffset) &&
           fixtureMember(&CTCInventoryMap::CreateMapMarkers) &&
           fixtureMember(&CTCInventoryMap::CreateMiniMapMarkers) &&
           fixtureMember(&CTCInventoryMap::GetRegionsToDisplay) &&
           fixtureMember(&CBankFile::FindIndexBySymbol) &&
           fixtureMember(&NUISystem::CManager::CreateComponent) &&
           fixtureMember(&NUISystem::CManager::CreateMenuEntryComponent) &&
           fixtureMember(&NUISystem::CManager::GetInstance) &&
           fixtureMember(&NUISystem::CManager::GetUIScale) &&
           fixtureMember(&NUISystem::CManager::OnOpenMenus);
}
int main(){assert(fixtureServices());start();for(unsigned i=0;i<8192;++i)scenario(i);assert(!unexpectedDeleteCalls);
 assert(regionCopies==192);
 puts("192 region references acquired and released");
 puts("006224c0_TEST PASS 8192 quest inventories");}

#endif
