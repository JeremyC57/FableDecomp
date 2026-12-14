#define TEST_JOINT
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <new>

class CThing;
class CBaseObject {};
class CThingPhysical {
public:
    unsigned char pad[142];
    short map;
    unsigned char pad2,flags;
    unsigned char pad3[30];
    float maximum,health;
};
static unsigned fetches,stores,cleanups,regions,lookups;
static int loaded;
static CThingPhysical* found;
static unsigned __int64 id;
#pragma pack(push,1)
class CBaseIntelligentPointer {
public:
    const CThingPhysical* value;
    CBaseIntelligentPointer():value(0){}
    virtual ~CBaseIntelligentPointer(){++cleanups;}
    CBaseObject* GetPItem() const {++fetches;return (CBaseObject*)value;}
    void SetPItem(CBaseObject* p){++stores;value=(const CThingPhysical*)p;}
};
template<class T>class CIntelligentPointer:public CBaseIntelligentPointer {
public:
    CIntelligentPointer(T* p){value=p;}
#if defined(TEST_ASSIGN) || defined(TEST_JOINT)
    CIntelligentPointer& operator=(const CIntelligentPointer&);
#else
    CIntelligentPointer& operator=(const CIntelligentPointer& o){SetPItem(o.GetPItem());return *this;}
#endif
};
#pragma pack(pop)
typedef CIntelligentPointer<const CThingPhysical> Pointer;
template<class T> bool __fastcall IS_THING_ALIVE(const T&);
class CWorldMap {
public:
    long GetLoadedRegion() const {assert(regions==1);++regions;return loaded;}
    long GetRegionNumberMapIsIn(long n)const{assert(n==-3 && !regions++);return 7;}
};
class CThingManager {
public:
    CThing* GetPThingWithUID(unsigned __int64 uid){assert(uid==id && !lookups++);return (CThing*)found;}
};
class World {
public:
    CWorldMap map;CThingManager manager;
    virtual void s0(){abort();} virtual void s1(){abort();} virtual void s2(){abort();}
    virtual CThingManager& GetThingManager(){assert(regions==2);return manager;}
    virtual void s4(){abort();} virtual void s5(){abort();} virtual void s6(){abort();}
    virtual void s7(){abort();} virtual void s8(){abort();} virtual void s9(){abort();}
    virtual void s10(){abort();} virtual void s11(){abort();} virtual void s12(){abort();}
    virtual const CWorldMap& PeekWorldMap()const{return map;}
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
public:
    unsigned pad[9];World* world;
    void set(){PMainGameComponent=this;}
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;
class CRGBColour {public:unsigned char b,g,r,a;};
class C2DVector;
class CEnginePrimitivePrepareInfo;
class CEnginePrimitiveHandle {};
namespace std {
template<class T>class allocator {};
template<class T,class A=allocator<T> >class vector {public:~vector(){}};
}
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    enum EElementType { ValueBar=1 };
    class CQuestInfoElement {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&){abort(); return 0;}
        virtual bool Update(){abort();return false;}
        virtual void Clear(){abort();}
        virtual EElementType GetType()const{abort();return ValueBar;}
        long id,script;
        float scale;
        unsigned handles[3];
        CQuestInfoElement(float s):id(0),script(0),scale(s){memset(handles,0,sizeof handles);}
    };
    class CQuestInfoElementBar:public CQuestInfoElement {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&){abort();return 0;}
        virtual bool Update();
        virtual EElementType GetType()const{return ValueBar;}
        float value,maximum,minimum;
        CRGBColour colour,fade;
        long first,second;
        bool valid;
        Pointer thing;
        unsigned __int64 uid;
        long map;
        CQuestInfoElementBar(float,float,const CRGBColour&,const CRGBColour&,long,long,float);
        void use(const C2DVector& a,const CEnginePrimitivePrepareInfo& b){
            CQuestInfoElementBar::DrawAt(a,b);CQuestInfoElementBar::GetType();CQuestInfoElement::Clear();
        }
    };
};
}
typedef NPlayerGui::CDrawQuestInfo Quest;
typedef Quest::CQuestInfoElementBar Bar;

static void pointerLife() {
    Pointer p(0),q(0);
#ifdef TEST_UPDATE
    p=q;
#endif
    p.SetPItem(q.GetPItem());
    Quest::CQuestInfoElement e(0);
    std::vector<CEnginePrimitiveHandle> handles;
}
int main(){
    assert(sizeof(Bar)==88 && sizeof(Pointer)==8 && sizeof(CThingPhysical)==184);
    assert(&CWorldMap::GetLoadedRegion && &CWorldMap::GetRegionNumberMapIsIn && &CThingManager::GetPThingWithUID);
    assert(&pointerLife && &Bar::use);
    World world;CMainGameComponent main;main.world=&world;main.set();
    CThingPhysical original,replacement;
    memset(&original,0,sizeof original);memset(&replacement,0,sizeof replacement);
    original.map=-11;
    for(unsigned i=0;i<16384;++i) {
        unsigned state=i%4;
        original.flags=state==1?1:state==2?32:0;
        original.health=float(int((i/4)%12)-1);
        original.maximum=i&128?8.0f:0.0f;
        unsigned words[23]={0};words[22]=57;
        Bar* bar=(Bar*)words;
        CRGBColour initial={8,27,43,101};
#ifdef TEST_JOINT
        new(bar) Bar(21,-3,initial,initial,65,71,1.0f);
        assert(bar->thing.value==0 && !bar->valid && bar->maximum==21);
#else
        bar->value=bar->maximum=21;bar->minimum=-3;bar->colour=initial;
#endif
        bar->thing.value=state?&original:0;
        bar->valid=(i&4)!=0;
        id=(i&8)?((unsigned __int64)i<<32)|3:0;
        bar->uid=id;bar->map=(i&16)?-3:0;
        loaded=(i&32)?7:8;
        found=(i&64)?&replacement:0;
        replacement.flags=(i&128)?1:0;
        fetches=stores=regions=lookups=cleanups=0;
#ifdef TEST_ALIVE
        assert(IS_THING_ALIVE(bar->thing)==(state>=2));
        assert(fetches==(state?2u:1u));
#elif defined(TEST_ASSIGN)
        Pointer p(found);
        Pointer& result=(bar->thing=p);
        assert(&result==&bar->thing && result.value==found && stores==1 && fetches==1);
        Pointer& same=(bar->thing=bar->thing);
        assert(&same==&bar->thing && same.value==found && stores==2 && fetches==2);
#else
#ifdef TEST_JOINT
        assert(bar->Update());
#else
        assert(bar->Bar::Update());
#endif
        bool region=state<2 && bar->valid && id && bar->map;
        bool lookup=region && loaded==7;
        bool change=lookup && found && !replacement.flags;
        assert(regions==(region?2u:0u) && lookups==unsigned(lookup));
        assert(stores==unsigned(change) && cleanups==unsigned(change));
        assert(bar->thing.value==(change?found:state?&original:0));
        if(state==3) {
            assert(bar->value==original.health && !bar->minimum && bar->maximum==original.maximum && bar->map==-11);
            if(original.maximum>0 && original.health>=0 && original.health<=original.maximum) {
                initial.r=(unsigned char)((8-int(original.health))*255/8);
                initial.g=(unsigned char)(int(original.health)*255/8);
                initial.b=0;
            }
        } else assert(bar->value==21 && bar->maximum==21 && bar->minimum==-3);
        assert(!memcmp(&initial,&bar->colour,sizeof initial));
#endif
        assert(words[22]==57);
    }
    puts("006463ff_GROUP PASS 16384");
    return 0;
}
