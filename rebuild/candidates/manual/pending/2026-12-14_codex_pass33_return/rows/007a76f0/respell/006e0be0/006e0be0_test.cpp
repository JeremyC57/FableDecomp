#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>

class CCharString {
public:
    const char* data;
    CCharString(const char* s,long=-1):data(s){}
    CCharString(const CCharString& s):data(s.data){}
    ~CCharString(){}
    const CCharString& operator=(const CCharString& s){data=s.data;return *this;}
    CCharString GetAsUpperCase()const{assert(!strcmp(data,"sparks"));return CCharString("SPARKS");}
    bool operator!=(const char* s)const{return strcmp(data,s)!=0;}
};
inline CCharString __fastcall operator+(const char* s,const CCharString& v){
    assert(!strcmp(s,"PARTICLE_") && !strcmp(v.data,"SPARKS"));return CCharString("PARTICLE_SPARKS");
}
struct Blob {unsigned long memory[128];};
template<class T> static T& at(void* p,int off){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+off);}
struct Record {void* item;unsigned refs;};
class CBaseObject;
class CThing {public:bool IsAffectedByBulletTime()const;};
class CBaseIntelligentPointer{public:Record* record;CBaseIntelligentPointer():record(0){}virtual ~CBaseIntelligentPointer(){if(record)--record->refs;}
    CBaseObject* GetPItem()const{return record?static_cast<CBaseObject*>(record->item):0;}
    void SetPItem(CBaseObject* obj){if(record)--record->refs;record=obj?at<Record*>(obj,4):0;if(record)++record->refs;}
};
template<class T>class CIntelligentPointer:public CBaseIntelligentPointer{};
class CDefClassBase;
template<class T>class CDefPointer{public:T* obj;CDefPointer(T* p):obj(p){if(obj)++at<unsigned>(obj,4);}
    CDefPointer(const CDefPointer& o):obj(o.obj){if(obj)++at<unsigned>(obj,4);}
    ~CDefPointer(){if(obj)--at<unsigned>(obj,4);}
};
class CDefinitionManager{protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);};
class CTCParticleAttachmentTracker{public:void SetParticleAsAttached(CThing&);};
class CTCSoundPlayer{public:unsigned long PlayAttachedCriteria(const CCharString&,bool,bool,bool,long);};
class CTCDParticleEmitter{protected:void ClearAttachments();public:
    void UpdateEmitterThingAttachment(bool,float);
    void AttachToThing(CThing&,long,const CCharString&,long,float);
};
static Blob actor,particle,owner,tracker,sound,base,definition,mgr,device;
static Record actorHandle={&actor,8},deviceHandle={&device,9};
static unsigned scenario,stages,seeDef,fetch,plays,tracked;
static const char* tag;
static long attachment,index;
static float offset;
static bool bullet;
struct Pair {unsigned type;void* component;};
inline bool CThing::IsAffectedByBulletTime()const{assert(this==reinterpret_cast<CThing*>(&actor));return bullet;}
inline void CTCParticleAttachmentTracker::SetParticleAsAttached(CThing& p){assert(this==reinterpret_cast<CTCParticleAttachmentTracker*>(&tracker) && &p==reinterpret_cast<CThing*>(&owner));++tracked;}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long ix){assert(this==reinterpret_cast<CDefinitionManager*>(&mgr) && ix==3);++fetch;return CDefPointer<CDefClassBase>(reinterpret_cast<CDefClassBase*>(&definition));}
inline unsigned long CTCSoundPlayer::PlayAttachedCriteria(const CCharString& s,bool a,bool b,bool c,long n){assert(this==reinterpret_cast<CTCSoundPlayer*>(&sound) && a && !b && !c && n==-1 && !strcmp(s.data,"PARTICLE_SPARKS"));++plays;return 1;}
inline void CTCDParticleEmitter::ClearAttachments(){assert(this==reinterpret_cast<CTCDParticleEmitter*>(&particle) && stages==0);++stages;}
inline void CTCDParticleEmitter::UpdateEmitterThingAttachment(bool force,float blend){
    assert(this==reinterpret_cast<CTCDParticleEmitter*>(&particle) && stages==1 && force && blend==1.0f);++stages;
    assert(at<unsigned char>(this,0x45)&1);
    assert(at<long>(this,0x24)==attachment && !strcmp(at<CCharString>(this,0x28).data,tag));
    assert(at<long>(this,0x2c)==index && at<float>(this,0x30)==offset);
    assert(at<Record*>(this,0x20)==&actorHandle && actorHandle.refs==9);
}
static void* __fastcall subdef(void* p,void*,const CCharString& n){
    assert(p==&base && !strcmp(n.data,"CEntitySoundDef"));++seeDef;static long info[2]={3,0};return scenario&1?info:0;
}
struct FixtureManager:CDefinitionManager{using CDefinitionManager::GetPDefFromGlobalIndex;};
struct FixtureEmitter:CTCDParticleEmitter{using CTCDParticleEmitter::ClearAttachments;};
static void exerciseFixtures(){
    CIntelligentPointer<CThing>* ptr=new CIntelligentPointer<CThing>;
    ptr->SetPItem(0);assert(ptr->GetPItem()==0);delete ptr;
    CCharString key("sparks");CCharString tmp=key.GetAsUpperCase();CCharString joined="PARTICLE_"+tmp;
    key=tmp;assert(key!="" && !strcmp(joined.data,"PARTICLE_SPARKS"));
    assert(!reinterpret_cast<CThing*>(&actor)->IsAffectedByBulletTime());
    reinterpret_cast<CTCParticleAttachmentTracker*>(&tracker)->SetParticleAsAttached(*reinterpret_cast<CThing*>(&owner));
    reinterpret_cast<CTCSoundPlayer*>(&sound)->PlayAttachedCriteria(joined,true,false,false,-1);
    reinterpret_cast<FixtureManager*>(&mgr)->GetPDefFromGlobalIndex(3);
    reinterpret_cast<FixtureEmitter*>(&particle)->ClearAttachments();
    at<unsigned char>(&particle,0x45)=1;at<Record*>(&particle,0x20)=&actorHandle;actorHandle.refs=9;
    tag="";at<CCharString>(&particle,0x28).data=tag;
    reinterpret_cast<FixtureEmitter*>(&particle)->UpdateEmitterThingAttachment(true,1.0f);
    actorHandle.refs=8;
}
int main(){
    static void* baseTable[15];baseTable[14]=reinterpret_cast<void*>(&subdef);
    at<void*>(&base,0)=baseTable;at<void*>(&base,0x1c)=&mgr;
    at<unsigned>(&definition,4)=11;at<void*>(&actor,0x70)=&base;at<void*>(&actor,4)=&actorHandle;at<void*>(&particle,4)=&owner;
    exerciseFixtures();
    for(scenario=0;scenario<16384;++scenario){
        bool hasSound=scenario&1,nonempty=scenario&2,hasDevice=scenario&4,hasSoundTC=scenario&8,hasTracker=scenario&16;bullet=(scenario&32)!=0;
        tag=(scenario&64)?"mount":"hand";index=(long)scenario%11-5;attachment=1L<<(scenario%6);offset=(float)((long)scenario%23-11)/8;
        Pair pairs[2];unsigned n=0;
        if(hasSoundTC){pairs[n].type=16;pairs[n++].component=&sound;}
        if(hasTracker){pairs[n].type=216;pairs[n++].component=&tracker;}
        at<unsigned>(&actor,0x20)=hasSoundTC?1u<<16:0;at<unsigned>(&actor,0x38)=hasTracker?1u<<24:0;
        at<void*>(&actor,0x44)=pairs;at<void*>(&actor,0x48)=pairs+n;at<void*>(&actor,0x4c)=pairs+n;
        at<CCharString>(&definition,0x48).data=nonempty?"noise":"";
        at<CCharString>(&device,0x140).data="sparks";at<unsigned char>(&device,0x44)=0;
        at<void*>(&particle,0x18)=hasDevice?&deviceHandle:0;at<void*>(&particle,0x20)=0;at<unsigned char>(&particle,0x45)=0;
        stages=seeDef=fetch=plays=tracked=0;
        CCharString name(tag);reinterpret_cast<CTCDParticleEmitter*>(&particle)->AttachToThing(*reinterpret_cast<CThing*>(&actor),attachment,name,index,offset);
        assert(stages==2 && seeDef==1 && fetch==unsigned(hasSound) && tracked==unsigned(hasTracker));
        assert(plays==unsigned(hasSound&&nonempty&&hasDevice&&hasSoundTC));
        assert(at<unsigned>(&definition,4)==11 && actorHandle.refs==9 && deviceHandle.refs==9);
        assert(bool(at<unsigned char>(&particle,0x45)&2)==!bullet && bool(at<unsigned char>(&device,0x44)&16)==(!bullet&&hasDevice));
        --actorHandle.refs;
    }
    std::printf("006e0be0_TEST PASS %u tracker, sound, attachment and particle timing cases\n",scenario);
}
