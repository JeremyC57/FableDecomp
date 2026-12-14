#define REAL_DTOR
#define REAL_CREATE
#define REAL_DRAW
#define REAL_GET
#define REAL_SET
#define REAL_INV
#define LIVE
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>

class CEnginePrimitivePrepareInfo {public:unsigned prefix[13];void* engine;};
class CCharString {
public:
    const char* value;
    CCharString(const char* x,long n=-1):value(x){assert(n==-1);}
    ~CCharString(){}
};
static void word(){CCharString s("CCreatureDef");}
class CWideString{};
class CInventoryDef;
class CCreatureDef;
class CDefClassBase;
class CGameDefinitionManager;
class CPersistContext;
class CTCParamsBase;
namespace NTCMessages {class CMessageBase;}
enum ETCInterfaceType{None};
template<class T> static T& argument(){abort();}
static unsigned char* screen;
static void** methods;
static unsigned removed,expected,events,icons,reads,draws,updates,freed,lookup,dec,live;
static int engine;
static float elapsed;
static double clockStart;
static long key;
static bool miss;
static unsigned offsetOf(const void* p){return unsigned(static_cast<const unsigned char*>(p)-screen);}
static void step(const void* p,unsigned offset){if(screen){assert(offsetOf(p)==offset);++events;}}
inline double __fastcall GFGetTime(){return clockStart+reads++*0.125;}
void operator delete(void* p) {
    if(p==screen)++freed;
    else free(p);
}
struct Definition{
    virtual void unused(){abort();}
    virtual void drop(){assert(!refs);++dec;}
    unsigned refs;
    unsigned pad[40];
    long index;
};
static Definition creature,inventory,prior;
template<class T>class CDefPointer{
public:
    Definition* data;
    CDefPointer(Definition* p=0):data(p){}
    ~CDefPointer(){}
};
struct DefinitionRecord{unsigned prefix[3];Definition* def;};
class CDefinitionManager {
protected:
    void LoadDef(unsigned long index)const{
        assert(index<10000);
        if(index==417)entries[index]->def=&creature;
        else {
            assert(index==unsigned(key) && key>0);
            ++lookup;
            entries[index]->def=miss?0:&inventory;
        }
    }
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);
public:
    unsigned before[41];
    DefinitionRecord** entries;
    CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;
    void force(){LoadDef(417);}
    template<class T> bool GetDef(long index,CDefPointer<const T>* output)const;
};
class CGameDefinitionManager : public CDefinitionManager {};
static CGameDefinitionManager manager;
#ifndef REAL_GET
template<class T> inline bool CDefinitionManager::GetDef(long index,CDefPointer<const T>* output)const{
    assert(index==key);
    if(index<=0)return false;
    ++lookup;
    if(miss)return false;
    output->data=&inventory;
    return true;
}
static void getService(){CDefPointer<const CInventoryDef> d;manager.GetDef(key,&d);}
#endif
struct BaseDefinition {
    virtual void f0(){} virtual void f1(){} virtual void f2(){} virtual void f3(){}
    virtual void f4(){} virtual void f5(){} virtual void f6(){} virtual void f7(){}
    virtual void f8(){} virtual void f9(){} virtual void f10(){} virtual void f11(){}
    virtual void f12(){} virtual void f13(){}
    virtual const long* sub(const CCharString& type)const{
        static const long id=417;
        assert(!strcmp(type.value,"CCreatureDef"));
        return &id;
    }
    unsigned pad[6];
    CDefinitionManager* definitions;
};
class CTCBase {
protected:
    const CGameDefinitionManager& GetDefinitionManager()const{return manager;}
public:
    void defGuard(){GetDefinitionManager();}
    void RemoveFromGlobalTCs(){
        assert((void*)this==(void*)screen && !events);
        memcpy(&methods,this,4);
        ++events;
    }
    virtual ~CTCBase(){
        if(screen){
            assert((void*)this==(void*)screen);
            assert(((unsigned*)screen)[4]==0);
            ++events;
        }
    }
    protected: virtual void OnSerialise(CPersistContext&,bool){abort();}
    public: virtual void OnRemove(){abort();}
    public: virtual void ConstructFromParams(const CTCParamsBase&){abort();}
    public: virtual void InitialActivate(){abort();}
    public: virtual void OnInitialActivate(){abort();}
    public: virtual void RenderUpdate(float){abort();}
    public: virtual bool HasFrameUpdate() const{abort();}
    public: virtual void FrameUpdate(){abort();}
    public: virtual void BulletTimeFrameUpdate(){abort();}
    public: virtual void Copy(const CTCBase&){abort();}
    public: virtual void OnDie(){abort();}
    public: virtual void OnKill(){abort();}
    public: virtual void OnLevelUnload(){abort();}
    public: virtual void OnSetInLimbo(bool){abort();}
    public: virtual bool Validate(CCharString&) const{abort();}
    public: virtual bool IsFreeForDeletion() const{abort();}
    public: virtual bool IsSerialiseCreatable() const{abort();}
    public: virtual bool IsSerialisableForHeroState() const{abort();}
    public: virtual bool IsComponentSerialisable() const{abort();}
    public: virtual bool IsDriver() const{abort();}
    public: virtual bool IsCopyable() const{abort();}
    public: virtual void HandleMessage(const NTCMessages::CMessageBase&){abort();}
public: void guard(unsigned i){
        switch(i){
        case 1: CTCBase::OnSerialise(argument<CPersistContext >(), argument<bool >());break;
        case 2: CTCBase::OnRemove();break;
        case 3: CTCBase::ConstructFromParams(argument<const CTCParamsBase >());break;
        case 5: CTCBase::InitialActivate();break;
        case 6: CTCBase::OnInitialActivate();break;
        case 7: CTCBase::RenderUpdate(argument<float >());break;
        case 8: CTCBase::HasFrameUpdate();break;
        case 9: CTCBase::FrameUpdate();break;
        case 10: CTCBase::BulletTimeFrameUpdate();break;
        case 12: CTCBase::Copy(argument<const CTCBase >());break;
        case 13: CTCBase::OnDie();break;
        case 14: CTCBase::OnKill();break;
        case 15: CTCBase::OnLevelUnload();break;
        case 16: CTCBase::OnSetInLimbo(argument<bool >());break;
        case 17: CTCBase::Validate(argument<CCharString >());break;
        case 18: CTCBase::IsFreeForDeletion();break;
        case 19: CTCBase::IsSerialiseCreatable();break;
        case 20: CTCBase::IsSerialisableForHeroState();break;
        case 23: CTCBase::IsComponentSerialisable();break;
        case 24: CTCBase::IsDriver();break;
        case 25: CTCBase::IsCopyable();break;
        case 27: CTCBase::HandleMessage(argument<const NTCMessages::CMessageBase >());break;
        }
    }
};
static void baseGuard(){CTCBase base;}
namespace NInventory {
class CTCInventoryBase {
protected:
    void SetPDef(long);
public:
    void assign(long index){SetPDef(index);}
};
}
class CTCInGameMenu {
public:
    virtual ~CTCInGameMenu();
#ifdef REAL_CREATE
    virtual void OnCreate();
#else
    virtual void OnCreate(){abort();}
#endif
#ifdef REAL_DRAW
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
#else
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&){abort();}
#endif
    virtual ETCInterfaceType GetInterfaceType()const{abort();}
    virtual CCharString GetClassTypeName()const{abort();}
    virtual void GlobalUpdate(bool){abort();}
    void force(unsigned k){
        switch(k){
#ifndef REAL_CREATE
        case 4:CTCInGameMenu::OnCreate();break;
#endif
#ifndef REAL_DRAW
        case 11:CTCInGameMenu::DrawPreparePrimitivesForRendering(argument<CEnginePrimitivePrepareInfo>());break;
#endif
        case 21:CTCInGameMenu::GetInterfaceType();break;
        case 22:CTCInGameMenu::GetClassTypeName();break;
        case 26:CTCInGameMenu::GlobalUpdate(false);break;
        }
    }
#ifdef REAL_SET
    void SetPDef(long);
#else
    void SetPDef(long n){assert(n==key);++lookup;}
#endif
};
typedef CTCInGameMenu Menu;
class CEnginePrimitiveHandle {
public:
    unsigned serial;
    CEnginePrimitiveHandle():serial(live++){}
    virtual ~CEnginePrimitiveHandle(){assert(serial==icons++);}
};
struct Node { Node *next,*prev; void* data; };
static Node head;
namespace std {
template<class T>class allocator{};
template<class T>struct less{};
template<class T>struct _Select1st{};
template<class K,class V>struct pair{K first;V second;};
template<class K,class V,class S,class C,class A>class _Rb_tree {
public:
    ~_Rb_tree(){step(this,0xe0);}
};
template<class T,class A=allocator<T> >class list{public:Node* sentinel;};
template<class T,class A=allocator<T> >class vector{
public:
    T *first,*last,*limit;
    T* erase(T* f,T* l){
        assert(f==first && l==last && removed==expected && offsetOf(this)==0x58);
        last=f;return f;
    }
    ~vector();
};
}
namespace NUISystem {
class CList {
protected:
    static std::list<CList*> GPreviousSelected;
};
std::list<CList*> CList::GPreviousSelected={&head};
class CComponent {
public:
    unsigned serial;
    CComponent(unsigned n):serial(n){}
    virtual ~CComponent(){if(screen)assert(removed++==serial);}
    virtual void update(float seconds){assert(updates++==serial && seconds==elapsed);}
    virtual void draw(void* target,void* a,long b,long* c,CComponent* d) {
        assert(target==&engine && !a && !b && !c && !d && draws++==serial && updates==draws);
    }
};
class CManager {
public:
    static CManager* __fastcall GetInstance();
    virtual void unused0(){abort();}
    virtual void unused1(){abort();}
    virtual void unused2(){abort();}
    virtual void unused3(){abort();}
    virtual void unused4(){abort();}
    virtual void unused5(){abort();}
    virtual void ClearObservers(){assert(events==1 && removed==expected && !((unsigned*)screen)[44] && !((unsigned*)screen)[45] && ((unsigned*)screen)[22]==((unsigned*)screen)[23]);++events;}
    virtual void unused7(){abort();}
    virtual void unused8(){abort();}
    virtual void unused9(){abort();}
    virtual void unused10(){abort();}
    virtual void unused11(){abort();}
    virtual void unused12(){abort();}
    virtual void unused13(){abort();}
    virtual void unused14(){abort();}
    virtual void unused15(){abort();}
    virtual void unused16(){abort();}
    virtual void unused17(){abort();}
    virtual void unused18(){abort();}
    virtual void unused19(){abort();}
    virtual void unused20(){abort();}
    virtual void unused21(){abort();}
    virtual void unused22(){abort();}
    virtual void unused23(){abort();}
    virtual void unused24(){abort();}
    virtual void unused25(){abort();}
    virtual void unused26(){abort();}
    virtual void unused27(){abort();}
    virtual void unused28(){abort();}
    virtual void ClearActionParams(){assert(events==2);++events;}
    virtual void unused30(){abort();}
    virtual void unused31(){abort();}
    virtual void unused32(){abort();}
    virtual void unused33(){abort();}
    virtual void unused34(){abort();}
    virtual void unused35(){abort();}
    virtual void unused36(){abort();}
    virtual void ClearBastardChild(){assert(events==3 && head.prev==&head && head.next==&head);++events;}
};
static CManager gui;
inline CManager* __fastcall CManager::GetInstance(){return &gui;}
}
typedef NUISystem::CComponent* Item;
typedef std::vector<Item> Items;
typedef std::vector<CEnginePrimitiveHandle> Handles;
typedef std::vector<CWideString> Names;
typedef std::vector<CCharString> Labels;
typedef std::pair<const CWideString,bool> Entry;
typedef std::_Rb_tree<CWideString,Entry,std::_Select1st<Entry>,std::less<CWideString>,std::allocator<Entry> > Map;
namespace std {
template<> inline Names::~vector(){step(this,0x28);}
template<> inline Labels::~vector(){if(screen)step(this,events==5?0x84:0x78);}
#ifndef LIVE
template<> inline Handles::~vector(){
    if(!screen)return;
    assert(offsetOf(this)==0x40 || offsetOf(this)==0x4c);
    for(CEnginePrimitiveHandle* p=first;p!=last;++p)p->~CEnginePrimitiveHandle();
    free(first);
}
#endif
}
static void services(){
    Names a;Labels b;Map c;
#ifndef LIVE
    Handles h;assert(&Items::erase);
#endif
}
static void populate(unsigned* data,unsigned count){
    live=icons=0;
    for(int slot=19;slot>=16;slot-=3){
        unsigned n=slot==19?count:count/2;
        if(!n)continue;
        CEnginePrimitiveHandle* h=(CEnginePrimitiveHandle*)malloc(n*sizeof(*h));assert(h);
        for(unsigned j=0;j<n;++j)new(h+j)CEnginePrimitiveHandle;
        data[slot]=unsigned(h);
        data[slot+1]=data[slot+2]=unsigned(h+n);
    }
    head.next=head.prev=&head;
    for(unsigned i=0;i<count;++i){
        Node* node=(Node*)malloc(sizeof(Node));assert(node);
        node->next=&head;node->prev=head.prev;node->data=0;
        head.prev->next=node;head.prev=node;
    }
}
int main(){
    assert(&CTCBase::guard && &CTCBase::defGuard && &CTCBase::RemoveFromGlobalTCs && &baseGuard);
    assert(&Menu::force && &NUISystem::CManager::GetInstance && &services);
    assert(&CDefinitionManager::force && &word && &GFGetTime);
#ifndef REAL_SET
    assert(&Menu::SetPDef);
#endif
#ifndef REAL_GET
    assert(&getService);
#endif
    assert(sizeof(Definition)==172);
    static DefinitionRecord record;
    static DefinitionRecord* table[10000];
    for(unsigned k=0;k<10000;++k)table[k]=&record;
    manager.entries=table;
    for(unsigned i=0;i<8192;++i){
        double aligned[36]={0};unsigned* state=(unsigned*)aligned;
        screen=(unsigned char*)state;
        Menu* p=(Menu*)state;
        creature.refs=inventory.refs=1;prior.refs=1+(i&1);
        miss=(i&8)!=0;key=long(i%17)-3;
        dec=lookup=0;
#ifdef REAL_GET
        CDefPointer<const CInventoryDef> output((i&1)?&prior:(i&2)?&inventory:0);
        Definition* old=output.data;
        bool got=manager.GetDef(key,&output);
        assert(lookup==unsigned(key>0) && got==(key>0 && !miss));
        assert(output.data==(got?&inventory:old));
        assert(inventory.refs==unsigned(1+(got && old!=&inventory)));
        assert(prior.refs==unsigned(1+(i&1)-(got && old==&prior)));
        prior.refs=1;inventory.refs=1;lookup=0;
#endif
#ifdef REAL_INV
        NInventory::CTCInventoryBase* inv=(NInventory::CTCInventoryBase*)state;
        inv->assign(key);
        assert(state[27]==unsigned(key) && lookup==unsigned(key>0));
        assert(state[26]==((key>0 && !miss)?unsigned(&inventory):0));
        lookup=0;inventory.refs=1;
#endif
#ifdef REAL_SET
        p->SetPDef(key);
        assert(state[5]==unsigned(key) && lookup==unsigned(key>0));
        assert(state[4]==((key>0 && !miss)?unsigned(&inventory):0));
        lookup=0;inventory.refs=1;
#endif
        memset(state,0,sizeof aligned);
        state[62]=0x12345678;
#ifdef REAL_CREATE
        BaseDefinition base;base.definitions=&manager;
        unsigned parent[30]={0};parent[28]=unsigned(&base);state[1]=unsigned(parent);
        key=i+1000;miss=false;creature.index=key;
        p->Menu::OnCreate();
        assert(lookup==1 && creature.refs==1);
#ifdef LIVE
        assert(state[4]==unsigned(&inventory) && inventory.refs==2 && state[5]==unsigned(key));
#endif
#endif
#if defined(REAL_DRAW) || defined(REAL_DTOR)
        unsigned total=i%9;
        Item* list=total?(Item*)malloc(total*sizeof(Item)):0;
        expected=removed=reads=updates=draws=events=freed=dec=0;
        for(unsigned j=0;j<total;++j)list[j]=new NUISystem::CComponent(expected++);
        state[22]=unsigned(list);state[23]=state[24]=unsigned(list+total);
#endif
#ifdef REAL_DRAW
        CEnginePrimitivePrepareInfo info;info.engine=&engine;
        bool open=(i&1)!=0;
        screen[12]=open;
        aligned[20]=double(i);
        elapsed=(i%5)*0.25f;clockStart=i+elapsed;
        p->Menu::DrawPreparePrimitivesForRendering(info);
        assert(draws==(open?total:0) && reads==(open?2u:0u));
        assert(aligned[20]==(open?clockStart+0.125:double(i)));
#ifndef LIVE
        for(unsigned j=0;j<total;++j)delete list[j];
        free(list);
#endif
#endif
#ifdef REAL_DTOR
        if(total && i%3==0){
            screen=0;delete list[total-1];list[total-1]=0;--expected;screen=(unsigned char*)state;
        }
        state[44]=state[45]=77;
        if(i&1)state[13]=unsigned(malloc(28));
        if(i&2)state[36]=unsigned(malloc(4));
        populate(state,(i>>1)%8);
        unsigned refCount=i%3;inventory.refs=refCount;
        state[4]=refCount?unsigned(&inventory):0;
        unsigned flags=(i>>4)&3;
        if(!methods || i%5==0)p->Menu::~CTCInGameMenu();
        else{
            typedef void* (Menu::*Scalar)(unsigned);
            Scalar fn;memcpy(&fn,methods,4);
            assert((p->*fn)(flags)==screen && freed==(flags&1));
        }
        assert(events==9 && removed==expected && icons==live && methods);
        assert(dec==unsigned(refCount==1) && inventory.refs==(refCount?refCount-1:0));
        assert(head.next==&head && head.prev==&head);
#endif
        assert(state[62]==0x12345678);
        screen=0;
    }
    puts("0047e07f_LOADERS PASS 8192");
    return 0;
}
