#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#include <cstdlib>

struct Storage { unsigned long words[96]; };
class C3DVector {public: float x,y,z;};
class CRightHandedSet {public: C3DVector up,forward;};
class CThing; class CTCParamsBase; class CBaseObject; class CTCBase; class CTCOwnedEntity;
class CPlayerManager {public:long GetMainPlayerNumber()const;};
class CTCBase {protected:const CPlayerManager& PeekPlayerManager()const;};
class PlayerView : public CTCBase {public: const CPlayerManager& get()const{return PeekPlayerManager();}};
class CCharString {public: const char* str; CCharString(const char*,long); ~CCharString();};
class CThing {public: const C3DVector& GetPos()const; CTCBase* AddTC(const CCharString&,bool,const CTCParamsBase*);};
class CThingObject {public: static CThingObject* __fastcall Create(long,const C3DVector&,long,const CRightHandedSet*,unsigned long,const CCharString&);};
class CTCOwnedEntity {public: void SetPOwner(CThing*);};
class CBaseIntelligentPointer {public:virtual ~CBaseIntelligentPointer();CBaseIntelligentPointer();CBaseObject* GetPItem() const;void SetPItem(CBaseObject*);private:CBaseObject* data;};
class CTCTavernGame {public:CThingObject* CreateGamePiece(long);};
template<class T> T& at(void* p,int o){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+o);}
#define CHECK(x) do { if(!(x)){std::printf("failed at %d state %u\n",__LINE__,state);std::exit(1);} }while(0)
static Storage game,piece,parent,physics,created,owned,appearance;
static unsigned state,test,strings;
static C3DVector position;
static CPlayerManager players;
struct Pair {long key;void* value;};
inline long CPlayerManager::GetMainPlayerNumber()const{CHECK(this==&players);return (test>>3)&7;}
inline const CPlayerManager& CTCBase::PeekPlayerManager()const{CHECK(this==reinterpret_cast<CTCBase*>(&game));return players;}
inline CCharString::CCharString(const char* s,long n):str(s){CHECK(s&&n==-1);++strings;}
inline CCharString::~CCharString(){CHECK(strings>0);--strings;}
inline const C3DVector& CThing::GetPos()const{CHECK(this==reinterpret_cast<CThing*>(&parent));return position;}
inline CThingObject* __fastcall CThingObject::Create(long idx,const C3DVector& pos,long player,const CRightHandedSet* rh,unsigned long flags,const CCharString& name){
    CHECK(state==0 && idx==long(test)-2048 && player==long((test>>3)&7) && !flags && !*name.str);
    CHECK(pos.x==position.x && pos.y==position.y && pos.z==position.z && rh->up.x==0 && rh->up.y==0 && rh->up.z==1 && rh->forward.x==0 && rh->forward.y==1 && rh->forward.z==0);
    ++state;return reinterpret_cast<CThingObject*>(&piece);
}
inline CTCBase* CThing::AddTC(const CCharString& name,bool construct,const CTCParamsBase* params){
    CHECK(this==reinterpret_cast<CThing*>(&piece) && !construct && !params);
    if(state==2){CHECK(!std::strcmp(name.str,"CTCCreatedEntity"));++state;return reinterpret_cast<CTCBase*>(&created);}
    CHECK(state==3 && !std::strcmp(name.str,"CTCOwnedEntity") && at<void*>(&created,16)==&parent);++state;return reinterpret_cast<CTCBase*>(&owned);
}
inline void CTCOwnedEntity::SetPOwner(CThing* obj){CHECK(this==reinterpret_cast<CTCOwnedEntity*>(&owned) && obj==reinterpret_cast<CThing*>(&parent) && state==4);++state;}
inline CBaseIntelligentPointer::CBaseIntelligentPointer():data(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){data=0;}
inline CBaseObject* CBaseIntelligentPointer::GetPItem()const{return data;}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){data=p;}
static void __fastcall physicsEnabled(void* p,void*,bool enabled){CHECK(p==&physics && state==1 && !enabled);++state;}
static void __fastcall drawable(void* p,void*,bool shown){CHECK(p==&piece && state==5 && !shown);++state;}
static void exerciseDirectCalls(){
    PlayerView* base=reinterpret_cast<PlayerView*>(&game);CHECK(&base->get()==&players && players.GetMainPlayerNumber()==0);
    CHECK(&reinterpret_cast<CThing*>(&parent)->GetPos()==&position);
    CRightHandedSet rhs={{0,0,1},{0,1,0}};CCharString empty("",-1),first("CTCCreatedEntity",-1),second("CTCOwnedEntity",-1);
    CHECK(CThingObject::Create(-2048,position,0,&rhs,0,empty)==reinterpret_cast<CThingObject*>(&piece));
    state=2;CThing* p=reinterpret_cast<CThing*>(&piece);p->AddTC(first,false,0);at<void*>(&created,16)=&parent;p->AddTC(second,false,0);
    reinterpret_cast<CTCOwnedEntity*>(&owned)->SetPOwner(reinterpret_cast<CThing*>(&parent));
    CBaseIntelligentPointer ptr;ptr.SetPItem(reinterpret_cast<CBaseObject*>(&piece));CHECK(ptr.GetPItem()==reinterpret_cast<CBaseObject*>(&piece));
}
int main(){
    exerciseDirectCalls();
    void* physicsMethods[37]={0};void* thingMethods[29]={0};physicsMethods[36]=reinterpret_cast<void*>(&physicsEnabled);thingMethods[28]=reinterpret_cast<void*>(&drawable);
    at<void*>(&game,4)=&parent;at<void*>(&physics,0)=physicsMethods;at<void*>(&piece,0)=thingMethods;at<void*>(&piece,0x60)=&physics;
    Pair comps[3]={{50,&created},{51,&owned},{91,&appearance}};at<Pair*>(&piece,0x44)=comps;at<Pair*>(&piece,0x48)=comps+3;
    at<unsigned long>(&piece,0x24)=(1UL<<18)|(1UL<<19);at<unsigned long>(&piece,0x28)=1UL<<27;
    for(test=0;test<8192;++test){
        state=0;at<void*>(&created,16)=0;position.x=float(test)-99;position.y=float(test%31);position.z=-float(test%19);
        unsigned char before=static_cast<unsigned char>(test),beforeApp=static_cast<unsigned char>(test>>5);
        at<unsigned char>(&piece,0x91)=before;at<unsigned char>(&appearance,0x59)=beforeApp;
        CHECK(reinterpret_cast<CTCTavernGame*>(&game)->CreateGamePiece(long(test)-2048)==reinterpret_cast<CThingObject*>(&piece));
        CHECK(state==6 && strings==0 && at<void*>(&created,16)==&parent && at<unsigned char>(&piece,0x91)==(before|2) && at<unsigned char>(&appearance,0x59)==(beforeApp|2));
    }
    std::puts("005ea9b0_TEST PASS 8192 created, owned and hidden game pieces");return 0;
}
