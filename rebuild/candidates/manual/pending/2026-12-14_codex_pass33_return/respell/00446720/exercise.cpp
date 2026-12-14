#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
static unsigned narrow,wide,translations,keyCalls;
static bool keyboardOk,emptyName;
static char observed[96];
class CCharString {
public:
    const char* data;
    CCharString():data(""){++narrow;}
    ~CCharString(){assert(narrow--);}
    const CCharString& operator=(const char* text){data=text;return *this;}
    bool operator!=(const char* text)const{return strcmp(data,text)!=0;}
};
class CWideString {
public:
    const wchar_t* text;
    CWideString():text(L""){++wide;}
    CWideString(const wchar_t* p):text(p){++wide;}
    CWideString(const CWideString& s):text(s.text){++wide;}
    ~CWideString(){assert(wide--);}
    const CWideString& operator=(const CWideString& s){text=s.text;return *this;}
    const CWideString& operator=(const wchar_t* s){text=s;return *this;}
    bool operator!=(const wchar_t* s)const{return wcscmp(text,s)!=0;}
};
namespace NGameText {
class CDataBank {
public:
    const wchar_t* title;
    const CWideString GetTextBySymbol(const CCharString& s)const{
        assert(strlen(s.data)<sizeof observed && !translations++);
        strcpy(observed,s.data);
        return CWideString(emptyName?L"":title);
    }
};
}
class CMainGameComponent {
protected: static CMainGameComponent* PMainGameComponent;
public:
    unsigned pad[5];
    NGameText::CDataBank* bank;
    static void set(CMainGameComponent* t){PMainGameComponent=t;}
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;
class CNewFrontendGameComponent {
    static CNewFrontendGameComponent* m_pNewFrontendGameComponent;
public:
    unsigned pad[24];
    NGameText::CDataBank* bank;
    static void set(CNewFrontendGameComponent* t){m_pNewFrontendGameComponent=t;}
};
CNewFrontendGameComponent* CNewFrontendGameComponent::m_pNewFrontendGameComponent;
class Keyboard {
public:
    virtual void zero(){abort();}
    virtual void one(){abort();}
    virtual void two(){abort();}
    virtual void three(){abort();}
    virtual bool GetKeyName(long key,CWideString& s)const{
        assert(key==30 && !keyCalls++);
        if(keyboardOk)s=L"A";
        return keyboardOk;
    }
};
class Input {public: unsigned pad[10]; Keyboard* keyboard;};
class CSystemManager {public: unsigned pad[22]; Input* input;};
static CSystemManager systemManager;
inline CSystemManager* __fastcall GFGetSystemManager(){return &systemManager;}
class CActionInputControl {public:long info[7];};
class CGamePlayerInterface {
public:
    static bool __fastcall GetActionName(const CActionInputControl&,CWideString&,bool);
};
static void checkAction(){
    { CCharString s; s=""; assert(!(s!="")); CWideString a,b; a=b; assert(!(a!=L"")); }
    assert(&NGameText::CDataBank::GetTextBySymbol && &GFGetSystemManager);
    NGameText::CDataBank gameBank={L"Game"},menuBank={L"Menu"};
    CMainGameComponent game;game.bank=&gameBank;
    CNewFrontendGameComponent menu;menu.bank=&menuBank;
    Keyboard kb;Input input;input.keyboard=&kb;systemManager.input=&input;
    const char* tags[]={"","LMB","RMB","MMB","MOUSE_MOVEMENT","MOUSE_WHEEL","MOUSE_WHEEL_UP","MOUSE_WHEEL_DOWN","MB4","MB5","MB6","MB7","MB8",""};
    int keys[]={0,42,54,57,30};
    const char* special[]={"","TEXT_GUI_KEY_LEFTSHIFT","TEXT_GUI_KEY_RIGHTSHIFT","TEXT_GUI_KEY_SPACE",""};
    for(unsigned i=0;i<16384;++i) {
        bool playing=(i&1)!=0,front=(i&2)!=0,brief=(i&4)!=0;
        keyboardOk=(i&8)!=0;emptyName=(i&16)!=0;
        CMainGameComponent::set(playing?&game:0);
        CNewFrontendGameComponent::set(front?&menu:0);
        int device=(i/32)%5,button=(i/160)%14,key=(i/160)%5;
        CActionInputControl control={{0,device,keys[key],0,button,0,0}};
        translations=keyCalls=0;
        char expected[96]="";
        const wchar_t* wanted=L"NULL";
        bool success=false;
        if(device==1)wanted=L"Assigned to Xbox pad - bugger";
        if(device==2) {
            if(key>=1 && key<=3){strcpy(expected,special[key]);success=true;wanted=L"";}
            if(key==4 && keyboardOk){wanted=L"A";success=true;}
        }
        if(device==3) {
            wanted=L"";
            if(button>0 && button<13){
                sprintf(expected,"TEXT_GUI_CONTROL_%s%s",tags[button],brief&&(button<4||button>=8)?"_ABBREVIATED":"");
                success=(playing||front)&&!emptyName;
            }
        }
        bool translated=expected[0]&&(playing||front);
        if(translated&&!emptyName)wanted=playing?L"Game":L"Menu";
        {
            CWideString result;
            assert(CGamePlayerInterface::GetActionName(control,result,brief)==success);
            assert(!wcscmp(result.text,wanted) && !narrow && wide==1);
            assert(translations==unsigned(translated) && (!translated||!strcmp(observed,expected)));
            assert(keyCalls==unsigned(device==2 && key==4));
        }
        assert(!wide);
    }
}
#define ADD_TICK
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

class CRGBColour { public: unsigned bits; };
class CCounter {};
class C2DVector;
class CEnginePrimitivePrepareInfo;
class CThingPhysical;
enum EGameAction { Use=4 };
enum EMiniGameType { None=0 };
static unsigned mode,requests,symbols,actions;
class CUserProfileManager {
public:
    static CUserProfileManager& __fastcall Get() { static CUserProfileManager manager; return manager; }
    bool GetAssignedInputForAction(EGameAction a,bool first,CActionInputControl* c) {
        assert(a==Use && first==(requests==0));
        for(int i=0;i<7;++i) assert(c->info[i]==0);
        ++requests;
        if (mode==0 || (first && mode==1)) return false;
        c->info[0]=57; c->info[1]=3; c->info[4]=mode==2?0:1;
        return true;
    }
};
class CEngineGraphic { public: long bankIndex; };
static unsigned reads;
class CTCInventoryItem {
public:
    CEngineGraphic graphic;
    const CEngineGraphic& GetEngineGraphic()const {++reads;return graphic;}
};
class CEnginePrimitiveHandle {};

namespace std {
template<unsigned N>class bitset {
public:
    unsigned bits[(N+31)/32];
    bool test(unsigned i)const {assert(i==26);return (bits[0]&(1u<<26))!=0;}
};
template<class T>class allocator {};
template<class T,class A=allocator<T> >class vector {
public:
    T *start,*finish,*limit;
#ifndef VALUES_GROUP
    ~vector() {}
#endif
    void push_back(const T& x) {
        assert(!start);
        start=(T*)malloc(sizeof(T));assert(start);
        *start=x;
        limit=finish=start+1;
    }
};
}
struct Pair {unsigned key; CTCInventoryItem* item;};
struct Thing {unsigned pad[8];std::bitset<274> bits;Pair *first,*last,*limit;unsigned char body[80];};
class CPlayerGuiDef { public: unsigned char pad[1128]; long graphics[9]; };
static CPlayerGuiDef gui;
class CPlayerGui {
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef(){return gui;}
};
class CCPPointerInfo {
public:
    unsigned refs;
    void (__fastcall* drop)(void*);
    void* data;
};
static CCPPointerInfo* saved[2];
static unsigned added;
template<class T>class CCountedPointer {
public:
    T* data;
    CCPPointerInfo* info;
    static void __fastcall DeleteData(void* p){ ::operator delete(p); }
#ifdef VALUES_GROUP
    CCountedPointer(T*);
    template<class U> CCountedPointer(const CCountedPointer<U>&);
    void ReleaseData();
#else
    CCountedPointer(T* p):data(p) {
        assert(p);
        info=new CCPPointerInfo;
        info->refs=1;info->data=p;info->drop=DeleteData;
    }
    template<class U>CCountedPointer(const CCountedPointer<U>& p):data(p.data),info(p.info){++info->refs;}
    void ReleaseData() {assert(info->refs==2);--info->refs;}
#endif
    ~CCountedPointer() {assert(info->refs>=2);--info->refs;}
};
template<class T>class CIntelligentPointer {
public:
    CIntelligentPointer(T* p){assert(!p);memset(this,0,12);}
};
static void initPointer(void* p){new(p) CIntelligentPointer<const CThingPhysical>(0);}
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    enum EElementType { BarType=1,CounterType=3 };
    class CQuestInfoElement {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&){abort();return 0;}
        virtual bool Update(){abort();return false;}
        virtual void Clear(){abort();}
        virtual EElementType GetType()const{abort();return BarType;}
        long id,script;
        float scale;
        unsigned handles[3];
        CQuestInfoElement(float s):id(0),script(0),scale(s){memset(handles,0,sizeof handles);}
        void force(){CQuestInfoElement::Update(); CQuestInfoElement::Clear();}
    };
    class CQuestInfoElementBar:public CQuestInfoElement {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&){abort();return 0;}
        virtual bool Update(){abort();return false;}
        virtual EElementType GetType()const{return BarType;}
        float value,maximum,minimum;
        CRGBColour colour,fade;
        long first,second;
        bool valid;
        unsigned char thing[15];
        unsigned __int64 uid;
        long map;
#if defined(VALUES_GROUP) || defined(BAR_CTOR)
        CQuestInfoElementBar(float,float,const CRGBColour&,const CRGBColour&,long,long,float);
#else
        CQuestInfoElementBar(float a,float b,const CRGBColour& c,const CRGBColour& f,long p,long q,float s)
          :CQuestInfoElement(s),value(a),maximum(a),minimum(b),colour(c),fade(f),first(p),second(q),valid(false),uid(0),map(0){}
#endif
        void force(const C2DVector& a,const CEnginePrimitivePrepareInfo& b){
            CQuestInfoElementBar::DrawAt(a,b);CQuestInfoElementBar::Update();CQuestInfoElementBar::GetType();
        }
    };
    class CQuestInfoElementCounter:public CQuestInfoElement {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&){abort();return 0;}
        virtual EElementType GetType()const{return CounterType;}
        const CCounter* counter;
        long graphic,value,maximum;
#if defined(VALUES_GROUP) || defined(COUNT_CTOR)
        CQuestInfoElementCounter(const CCounter&,long,float);
#else
        CQuestInfoElementCounter(const CCounter& c,long g,float s):CQuestInfoElement(s),counter(&c),graphic(g),value(0),maximum(0){}
#endif
#if defined(VALUES_GROUP) || defined(NUMBER_CTOR)
        CQuestInfoElementCounter(long,long,float);
#else
        CQuestInfoElementCounter(long g,long m,float s):CQuestInfoElement(s),counter(0),graphic(g),value(0),maximum(m){}
#endif
        void force(const C2DVector& a,const CEnginePrimitivePrepareInfo& b){
            CQuestInfoElementCounter::DrawAt(a,b);CQuestInfoElementCounter::GetType();
        }
    };
    class CQuestInfoElementTick:public CQuestInfoElement {
    public:
        long graphic,text; bool tick;
        CQuestInfoElementTick(const CWideString& t,bool b,float s):CQuestInfoElement(s),graphic(0),text(wcscmp(t.text,L"Game")?0:93),tick(b){}
    };
    class CQuestInfoElementMiniGameBar:public CQuestInfoElement {
    public:
        EMiniGameType type;
        float percentage;
        CRGBColour colour,fade;
        bool updatable;
        long graphic;
        std::vector<long> extra;
        CQuestInfoElementMiniGameBar(EMiniGameType t):CQuestInfoElement(2.0f),type(t),percentage(0),updatable(true),graphic(0){
            memset(&extra,0,sizeof extra);
            fade.bits=colour.bits=0xffffffff;
        }
    };
private:
    void AddElement(CCountedPointer<CQuestInfoElement> p) {
        assert(added<2 && p.info && p.info->refs==2 && p.data==p.info->data);
        p.data->id=700+added;
        ++p.info->refs;saved[added++]=p.info;
    }
public:
    long GetScriptSpriteBySymbol(const CCharString& s)const{++symbols;return 0;}
    long AddBar(float,float,const CRGBColour&,const CRGBColour&,const CCharString&,const CCharString&,float);
    long AddCounter(const CCounter&,const CCharString&,float);
    long AddTick(EGameAction,bool,float);
    long AddMiniGameBar(EMiniGameType,long);
    void force(){assert(&CDrawQuestInfo::AddElement);}
};
}
typedef NPlayerGui::CDrawQuestInfo Quest;
typedef Quest::CQuestInfoElement Element;
typedef Quest::CQuestInfoElementBar Bar;
typedef Quest::CQuestInfoElementCounter Counter;
typedef Quest::CQuestInfoElementTick Tick;
typedef Quest::CQuestInfoElementMiniGameBar Mini;
#ifndef VALUES_GROUP
template<class T> static void forceType(T* p) {
    CCountedPointer<T> owned(p);
    CCountedPointer<Element> shared(owned);
    owned.ReleaseData();
}
#endif
static void release() {
    for(unsigned i=0;i<added;++i){
        assert(saved[i] && saved[i]->refs==1);
        saved[i]->drop(saved[i]->data);
        delete saved[i];
    }
    added=0;
}
class CBaseIntelligentPointer {
public: virtual ~CBaseIntelligentPointer(){}
};
static void baseLife(CBaseIntelligentPointer* p){p->CBaseIntelligentPointer::~CBaseIntelligentPointer();}
static void fixtureConstructors(const CWideString& text,const CRGBColour& colour,const CCounter& source) {
    Tick t(text,true,2);
    Mini m(None);
#if !defined(VALUES_GROUP) && !defined(BAR_CTOR)
    Bar bar(1,2,colour,colour,0,0,1);
#endif
#if !defined(VALUES_GROUP) && !defined(COUNT_CTOR)
    Counter counter(source,0,1);
#endif
#if !defined(VALUES_GROUP) && !defined(NUMBER_CTOR)
    Counter count(0,0,1);
#endif
}
int main(){
    assert(&fixtureConstructors && &baseLife);
#ifndef VALUES_GROUP
    std::vector<CEnginePrimitiveHandle> empty;
#endif
    assert(sizeof(Bar)==88 && sizeof(Counter)==44 && sizeof(Tick)==40 && sizeof(Mini)==64);
    assert(&Element::force && &Bar::force && &Counter::force && &initPointer);
    assert(&Quest::force && &Quest::GetScriptSpriteBySymbol);
    assert(&CUserProfileManager::Get && &CUserProfileManager::GetAssignedInputForAction);
    assert(&CGamePlayerInterface::GetActionName);
    assert(&CPlayerGui::PeekGuiDef && &CTCInventoryItem::GetEngineGraphic);
    assert(&std::bitset<274>::test && &std::vector<long>::push_back);
#ifndef VALUES_GROUP
    void (*bindBar)(Bar*)=forceType<Bar>;void (*bindCounter)(Counter*)=forceType<Counter>;
    void (*bindTick)(Tick*)=forceType<Tick>;void (*bindMini)(Mini*)=forceType<Mini>;
    assert(bindBar && bindCounter && bindTick && bindMini);
#else
    assert(&CCountedPointer<Bar>::DeleteData && &CCountedPointer<Mini>::DeleteData && &CCountedPointer<Tick>::DeleteData);
#endif
#if defined(ADD_BAR) || defined(ADD_COUNTER) || defined(ADD_TICK) || defined(ADD_MINI) || defined(VALUES_GROUP)
    checkAction();
    NGameText::CDataBank bank={L"Game"};
    CMainGameComponent component;component.bank=&bank;
    CMainGameComponent::set(&component);CNewFrontendGameComponent::set(0);emptyName=false;
    Quest q;
#endif
    for(int i=0;i<8192;++i) {
#if defined(ADD_COUNTER) || defined(COUNT_CTOR) || defined(VALUES_GROUP)
        CCounter source;
#endif
        CRGBColour colour={i+9u},fade={i*371u};
        
        float scale=(i%7)*0.5f;
        symbols=0;
#if defined(ADD_BAR) || defined(VALUES_GROUP)
        assert(q.AddBar(15.5f,-4.5f,colour,fade,a,b,scale)==700 && added==1 && symbols==2);
        Bar* bar=(Bar*)saved[0]->data;
#elif defined(BAR_CTOR)
        Bar value(15.5f,-4.5f,colour,fade,a.id-8,b.id-8,scale);Bar* bar=&value;
#endif
#if defined(ADD_BAR) || defined(BAR_CTOR) || defined(VALUES_GROUP)
        assert(bar->value==15.5f && bar->maximum==15.5f && bar->minimum==-4.5f && bar->scale==scale);
        assert(bar->first==a.id-8 && bar->second==b.id-8 && !bar->valid && !bar->uid && !bar->map);
        assert(bar->colour.bits==colour.bits && bar->fade.bits==fade.bits && bar->GetType()==Quest::BarType);
        release();
#endif
        symbols=0;
#if defined(ADD_COUNTER) || defined(VALUES_GROUP)
        assert(q.AddCounter(source,a,scale)==700 && added==1 && symbols==1);
        Counter* count=(Counter*)saved[0]->data;
#elif defined(COUNT_CTOR)
        Counter counter(source,a.id-8,scale);Counter* count=&counter;
#endif
#if defined(ADD_COUNTER) || defined(COUNT_CTOR) || defined(VALUES_GROUP)
        assert(count->counter==&source && count->graphic==a.id-8 && !count->value && !count->maximum && count->scale==scale);
        assert(count->GetType()==Quest::CounterType);
        release();
#endif
#if defined(NUMBER_CTOR) || defined(VALUES_GROUP)
        Counter total(a.id,b.id,scale);
        assert(!total.counter && total.graphic==a.id && !total.value && total.maximum==b.id && total.scale==scale);
#endif
#if defined(ADD_TICK) || defined(VALUES_GROUP)
        mode=(i/2)%4;requests=translations=0;
        bool checked=(i&1)!=0,ok=mode==1 || mode==3;
        long result=q.AddTick(Use,checked,scale);
        assert(requests==(mode<2?2u:1u) && translations==unsigned(ok));
        assert(result==(ok?700:-1) && added==unsigned(ok));
        if(ok){Tick* tick=(Tick*)saved[0]->data;assert(tick->tick==checked && tick->text==93 && tick->scale==scale);}
        release();
#endif
#if defined(ADD_MINI) || defined(VALUES_GROUP)
        for(int j=0;j<9;++j)gui.graphics[j]=i*4+j;
        Thing thing;memset(&thing,0,sizeof thing);
        bool absent=(i&16)!=0,dead=(i&32)!=0,has=(i&64)!=0;
        CTCInventoryItem item;item.graphic.bankIndex=91;
        Pair pair={26,&item};thing.first=&pair;thing.last=thing.limit=&pair+1;
        thing.body[65]=dead?1:0;thing.bits.bits[0]=has?(1u<<26):0;
        int t=i%9;reads=0;
        assert(q.AddMiniGameBar((EMiniGameType)t,absent?0:reinterpret_cast<long>(&thing))==700);
        assert(added==(t==6?2u:1u));
        Mini* mini=(Mini*)saved[0]->data;
        assert((int)mini->type==t && mini->colour.bits==0xff00ff00u);
        assert(mini->fade.bits==(t>=3 && t<=5?0xffff0000u:0xffffffffu));
        bool inventory=t==6 && !absent && !dead && has;
        long graphic=t==1?gui.graphics[0]:t>=2 && t<=5?gui.graphics[t+1]:inventory?91:0;
        assert(mini->graphic==graphic && reads==unsigned(inventory));
        if(t==6){
            Counter* c=(Counter*)saved[1]->data;
            assert(!c->counter && !c->maximum && c->scale==1 && c->graphic==gui.graphics[7]);
            assert(mini->extra.finish==mini->extra.start+1 && mini->extra.start[0]==701);
            free(mini->extra.start);
        } else assert(!mini->extra.start);
        release();
#endif
    }
    puts("00446720_GROUP PASS 16384 and 8192");return 0;
}
