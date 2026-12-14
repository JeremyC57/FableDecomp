#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCHEROMORPH_KILLPARTICLES
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#else
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#endif
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#endif
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_HERO_PARTICLE_MORPHS_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CDefinitionManager.h"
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


#ifndef FABLE_TEST_REAL_POINTERS
template void std::list<Pointer>::push_back(const Pointer&);
#endif
static void validate(Link& head,const unsigned* ids,unsigned count){
    Link* last=&head;
    unsigned refs[4]={3,3,3,3};
    for(unsigned i=0;i<count;++i){
        Link* cur=last->next;
        assert(cur!=&head && cur->previous==last);
        assert(cur->item().Get()==things[ids[i]].ptr());
        ++refs[ids[i]];
        last=cur;
    }
    assert(last->next==&head && head.previous==last);
    for(unsigned i=0;i<4;++i)assert(nodes[i].refcount==refs[i]);
}


const float DELTA_NOTIONAL_ZERO=0.0001f;
static Image<CThingBaseDef> rootDef;
static Image<CHeroMorphDef> morph;
static Image<CTCHeroMorph> hero;
static Image<CTCDParticleEmitter> drivers[4];
static Image<CThing> parent;
static Image<CDefinitionManager> manager;
static CDefClassBase::CSubDefInfo info;
static C3DVector position;
static EHeroMorphType kind;
static float strength;
static unsigned seed, loads, queried, found, created, attached, named, emptyName, inspected;
static unsigned char tableEntry[16];
static void* directory[4];
static unsigned& refs(){return *reinterpret_cast<unsigned*>(morph.data+4);}

CCharString::CCharString():PStringData(0){}
CCharString::CCharString(const char* s,long n):PStringData(0){
    assert(n==-1);
    if(*s){assert(!strcmp(s,"CHeroMorphDef"));++queried;}
    else ++emptyName;
}
CCharString::~CCharString(){assert(!PStringData);}
CDefString::operator CCharString()const{
    assert(TablePos==long(seed+73));
    ++named;
    return CCharString();
}
struct Lookup {
    virtual const CDefClassBase::CSubDefInfo* lookup(const CCharString&)const{
        assert((const void*)this==rootDef.data && queried==1 && !found);
        ++found;
        return &info;
    }
};
#ifdef FABLE_TEST_REAL_POINTERS
void CDefinitionManager::LoadDef(unsigned long n) const{
    assert(this==manager.ptr() && n==unsigned(info.DefIndex) && found==1 && !loads);
    ++loads;
}
#else
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n){
    assert(this==manager.ptr() && n==info.DefIndex && found==1 && !loads);
    ++loads;
    ++refs();
    return CDefPointer<CDefClassBase>(morph.ptr());
}
#endif
typedef CParticleMorphs::CEntry Entry;
static Entry sequence[4];
static unsigned amount;
bool CParticleMorphs::GetAllMorphsOfType(EHeroMorphType type,std::vector<Entry>& list)const{
    assert((const void*)this==morph.data+0x48 && type==kind);
    assert(refs()==8 && loads==1 && list.empty());
    ++inspected;
    if(amount){
        Entry* p=static_cast<Entry*>(malloc(sizeof(Entry)*amount));
        for(unsigned j=0;j<amount;++j)new(p+j)Entry(sequence[j]);
        Entry* bounds[]={p,p+amount,p+amount};
        memcpy(&list,bounds,sizeof(bounds));
    }
    return (seed&32)==0;
}
const C3DVector& CThing::GetPos() const{
    assert(this==parent.ptr() && inspected==1);
    return position;
}
static unsigned chosen[4], expected;
static bool blends(const Entry& e){return e.Blending && e.SecondParticleIndex>0;}
static CThing* create(long n,bool blending,const C3DVector& p,bool flag){
    assert(created<expected && &p==&position && !flag && refs()==8);
    unsigned id=chosen[created++];
    assert(sequence[id].ParticleIndex==n && blends(sequence[id])==blending);
    return (seed+id)%7==0?0:things[id].ptr();
}
CThing* CTCDParticleEmitter::Create(long n,const C3DVector& p,bool flag){
    return create(n,false,p,flag);
}
CThing* CTCDParticleEmitter::Create(long n,long end,float t,const C3DVector& p,bool flag){
    CThing* result=create(n,true,p,flag);
    Entry& e=sequence[chosen[created-1]];
    float span=e.EndAtMorphStrength-e.StartAtMorphStrength;
    float check=span>0.0001f?(strength-e.StartAtMorphStrength)/span:1.0f;
    assert(e.SecondParticleIndex==end && fabs(t-check)<0.00001);
    return result;
}
void CTCDParticleEmitter::AttachToThing(CThing& subject,long how,const CCharString&,long index,float delay){
    unsigned id=chosen[created-1];
    Entry& e=sequence[id];
    assert(&subject==parent.ptr() && this==drivers[id].ptr() && delay==0.0f);
    assert(e.Location!=MESH_LOCATION_NONE && how==6+2*int(e.Location));
    assert(index==(how==8?0:e.LocationIndex));
    ++attached;
}
// This fixture method is a test-only entry to the private AddParticles.
void CTCHeroMorph::KillParticles(){AddParticles(kind,strength);}

int main(){
    Lookup lookup;
    void* slots[15]={0};
    slots[14]=(*reinterpret_cast<void***>(&lookup))[0];
    put(rootDef.data,0,slots);
    put(rootDef.data,0x1c,manager.ptr());
    put(parent.data,0x70,rootDef.ptr());
    put(hero.data,4,parent.ptr());
    put(manager.data,0xa4,directory);
    put(tableEntry,12,morph.ptr());
    for(seed=0;seed<4096;++seed){
        prepare();
        Link head;
        empty(head,reinterpret_cast<Handles*>(hero.data+0x14));
        memset(directory,0,sizeof(directory));
        info.DefIndex=seed%4;
        directory[info.DefIndex]=tableEntry;
        refs()=7;
        kind=EHeroMorphType(seed%19);
        amount=(seed%11==0)?0:4;
        float values[]={0.25f,0.5f,0.75f,0.49995f,0.75005f,0.7502f,0.0f,0.99995f};
        strength=values[(seed>>6)%8];
        unsigned ids[4],count=0,needAttach=0,needName=0;
        loads=queried=found=created=attached=named=emptyName=inspected=expected=0;
        for(unsigned j=0;j<4;++j){
            Entry& e=sequence[j];
            e.MorphType=kind;
            e.Blending=(seed&(1u<<j))!=0;
            e.Location=EMeshLocationPoint((seed+j)%4);
            unsigned name=seed+73;
            memcpy(&e.LocationName,&name,4);
            e.LocationIndex=seed*4+j+2;
            e.ParticleIndex=100+j;
            e.SecondParticleIndex=(seed&16)?-1:long(200+j);
            e.StartAtMorphStrength=(j&1)?0.5f:0.25f;
            e.EndAtMorphStrength=j==1?0.5f:j==2?0.75f:1.0f;
            bool dead=(seed+j)%5==0;
            things[j].data[0x91]=dead?1:0;
            things[j].data[0x29]=8;
            put(things[j].data,0x5c,drivers[j].ptr());
            if(j>=amount || (seed&32) || strength+0.0001f<e.StartAtMorphStrength ||
                    strength-0.0001f>e.EndAtMorphStrength)continue;
            chosen[expected++]=j;
            if(dead || (seed+j)%7==0)continue;
            ids[count++]=j;
            if(e.Location!=MESH_LOCATION_NONE)++needAttach;
            if(e.Location>=MESH_LOCATION_DUMMY)++needName;
        }
        hero.ptr()->KillParticles();
        assert(loads==1 && inspected==1 && refs()==7 && created==expected);
        assert(attached==needAttach && named==needName && emptyName==needAttach-needName);
        validate(head,ids,count);
        release(head);
        for(unsigned j=0;j<4;++j)assert(nodes[j].refcount==3);
    }
    puts("0071c7c0_TEST PASS 4096 particle morphs");
}
