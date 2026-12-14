#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTCARDS
#define FABLE_RETAIL_CQUESTMANAGER_QUESTCARDTYPES
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTCQUESTCARD_FEATACCESSORS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CARD_ACTIVATION_PASS33
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GUILDSEALRECALLPOS
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"
#include "engine/CPlayerGui.h"
#include "engine/CQuestManager.h"
#include "engine/CWorld.h"
typedef CIntelligentPointer<CThing> Pointer;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* ptr() { return reinterpret_cast<T*>(data); }
};
static CBaseObjectPointer*& record(void* thing) {
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(thing)+4);
}
#ifndef FABLE_TEST_REAL_POINTERS
CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(record(this))--record(this)->refcount;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& p=record(const_cast<CBaseIntelligentPointer*>(this));
    if(p && !p->object){--p->refcount; p=0;}
    return p?p->object:0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
    assert(!record(this));
    if(object){
        assert(record(object));
        record(this)=record(object);
        ++record(this)->refcount;
    }
}
#endif
static Image<CThing> things[4];
static CBaseObjectPointer nodes[4];
static void prepare(){
    assert(sizeof(Pointer)==8);
    for(int i=0;i<4;++i){
        nodes[i].refcount=3;
        nodes[i].object=things[i].ptr();
        record(things[i].ptr())=nodes+i;
    }
}

static void put(unsigned char* p,int n,void* value){
    memcpy(p+n,&value,4);
}
#ifndef FABLE_TEST_REAL_POINTERS
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* p){
    SetPItem(p);
}
#endif

typedef std::list<Pointer> Handles;
struct Link {
    Link* next;
    Link* previous;
    unsigned words[2];
    Pointer& item(){return *reinterpret_cast<Pointer*>(words);}
};
static void empty(Link& head,Handles* values){
    head.next=head.previous=&head;
    memcpy(values,&head.next,4);
}
static void release(Link& head){
    while(head.next!=&head){
        Link* p=head.next;
        head.next=p->next;
        p->item().~Pointer();
        free(p);
    }
}


static Image<CQuestManager> manager;
static Image<CPlayerGui> gui;
static Image<CTCQuestCard> tc;
static Image<CQuestCardDef> definition;
static unsigned char world[0x200];
static CThing* card;
static bool activatable, blocked, activated, load;
static long feature;
static int cleared, queried, checked, started, limbo, removed, refreshed;
static Link head;
static unsigned refs(){
    unsigned value;
    memcpy(&value,definition.data+4,4);
    return value;
}
static CCountedPointer<CPlayerGui> singleton(){
    CCountedPointer<CPlayerGui> p;
    p.Data=gui.ptr();
    return p;
}
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass=singleton();
template<> void std::_List_base<CQuestManager::CObjective,std::allocator<CQuestManager::CObjective> >::clear(){
    assert((void*)this==manager.data+0x74 && !cleared);
    ++cleared;
}
#ifndef FABLE_TEST_REAL_POINTERS
template<> void std::list<Pointer>::push_back(const Pointer& handle){
    assert((void*)this==manager.data+0x5c && handle.Get()==card);
    Link* link=static_cast<Link*>(malloc(sizeof(Link)));
    link->next=link->previous=&head;
    head.next=head.previous=link;
    new(link->words) Pointer(card);
}
void CThing::SetAsGameStatePersisted(bool set){
    assert(this==card && set && limbo==1);
    reinterpret_cast<unsigned char*>(this)[0x92]|=0x20;
}
#endif
bool CTCQuestCard::IsActivatable()const{
    assert(cleared==1 && this==tc.ptr() && !queried);
    ++queried;
    return activatable;
}
void CThing::SetInLimbo(bool set){
    assert(set && this==card && started==1 && head.next!=&head && !limbo);
    assert(head.next->item().Get()==card);
    ++limbo;
}
void CPlayerGui::UpdateMiniMapMarkers(bool all){
    assert(this==gui.ptr() && !all && !refreshed);
    assert(limbo==1 && (reinterpret_cast<unsigned char*>(card)[0x92]&0x20));
    ++refreshed;
}
CCharString::~CCharString(){assert(!PStringData);}

CCharString::CCharString():PStringData(0){}
CCharString CTCQuestCard::GetRegionName()const{
    assert(this==tc.ptr() && refs()==8 && queried==1);
    return CCharString();
}
bool CQuestManager::IsActiveQuestBetweenQuestStartAndFinishScreensInRegion(const CCharString&) const{
    assert(this==manager.ptr() && refs()==8 && !checked);
    ++checked;
    return blocked;
}
bool CQuestManager::ActivateQuest(const CCharString& name,bool scripted,bool resources){
    assert(this==manager.ptr() && (const void*)&name==tc.data+0x28 && checked==1);
    assert(scripted && resources==load && refs()==8 && !started);
    ++started;
    return activated;
}
CDefString CThing::GetDefName()const{
    assert(this==card && limbo==1);
    return CDefString();
}
CDefString::operator CCharString()const{return CCharString();}
void CQuestManager::RemoveAvailableQuestCardType(const CCharString&){
    assert(this==manager.ptr() && refs()==8 && !removed);
    ++removed;
}

int main(){
    for(unsigned seed=0;seed<4096;++seed){
        prepare();
        memset(manager.data,0,sizeof(manager.data));
        memset(tc.data,0,sizeof(tc.data));
        memset(world,0xa9,sizeof(world));
        put(manager.data,0x7c,world);
        empty(head,reinterpret_cast<Handles*>(manager.data+0x5c));
        unsigned id=seed%4;
        card=things[id].ptr();
        unsigned char* data=things[id].data;
        bool absent=(seed&4)!=0, dead=(seed&8)!=0;
        activatable=(seed&16)!=0;
        activated=(seed&32)!=0;
        bool missing=(seed&64)!=0;
        feature=long(seed)-2048;
        unsigned entry[2]={108,reinterpret_cast<unsigned>(tc.data)};
        put(data,0x44,entry);put(data,0x48,entry+2);put(data,0x4c,entry+2);
        data[0x91]=dead?1:0;
        data[0x92]=0;
        unsigned bit=1<<12;
        memcpy(data+0x2c,&bit,4);
        tc.ptr()->SetFeatIndex(feature);
        unsigned count=7;
        memcpy(definition.data+4,&count,4);
        if(!missing)put(tc.data,12,definition.ptr());
        cleared=queried=checked=started=limbo=removed=refreshed=0;
        bool live=!absent && !dead;

        blocked=(seed&128)!=0;
        load=(seed&256)!=0;
        bool inspect=live && activatable && !missing;
        bool ok=inspect && !blocked && activated;
        bool result=manager.ptr()->ActivateQuestCard(absent?0:card,load);
        assert(checked==int(inspect) && started==int(inspect && !blocked));
        assert(removed==int(ok));
        for(int j=0;j<0x200;++j)
            assert(world[j]==(ok && j>=0x154 && j<0x164 ? 0 : 0xa9));
        assert(result==ok && cleared==1 && queried==int(live));
        assert(limbo==int(ok) && refreshed==int(ok) && refs()==7);
        assert(data[0x92]==(ok?0x20:0));
        assert((head.next!=&head)==ok);
        if(ok)assert(head.next==head.previous && head.next->item().Get()==card);
        assert(nodes[id].refcount==(ok?4u:3u));
        release(head);
        assert(nodes[id].refcount==3);
    }
    puts("004b4aa0_TEST PASS 4096 card activations");
    return 0;
}
