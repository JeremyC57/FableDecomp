#include <cstdio>
#include <cassert>
#include <cstring>
#ifdef TITLE_CHAIN
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_NAMED_SOURCE_PASS33
#endif
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_HERO_TITLE_ASSIGN_PASS33
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CTCHERO_GETTITLE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#include "fable_compiler.h"
#include "engine/fable_nscript_forward.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTCHero.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"


#ifdef TITLE_CHAIN
#include "engine/CTCOpinionSource.h"
#endif
namespace {
const CGameDefinitionManager* defs;
CTCHero* hero;
CThing* owner;
CWorld* world;
COpinionReactionManager* manager;
CDefClassBase* definition;
CHeroTitleDef* nextTitle;
CHeroTitleDef* oldTitle;
const CCharString* titleName;
const CCharString* componentName;
unsigned defCalls,subCalls,worldCalls,attaches,strings,released,destroyed,pushed;
long index;
bool hasDef,hasTitle,success;
void FABLE_FASTCALL ReleaseTitle(const CDefPointeeBase* p,void*) {
    assert(p==oldTitle && !p->IVRefCount); ++destroyed;
}
template<class T> void require(T member) {assert(member!=0);}
template<class T> void field(void* p,unsigned offset,T value) {
    memcpy(static_cast<unsigned char*>(p)+offset,&value,sizeof(value));
}
template<class T> T readField(const void* p,unsigned offset) {
    T value; memcpy(&value,static_cast<const unsigned char*>(p)+offset,sizeof(value)); return value;
}
struct Access : CTCBase {
    static void services() {require(&Access::GetDefinitionManager); require(&Access::GetWorld);}
};
}
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager() const {
    assert(this==hero); return *defs;
}
inline CWorld& CTCBase::GetWorld() const {
    assert(this==hero); ++worldCalls; return *world;
}
#ifdef TITLE_CHAIN
struct DefinitionAccess : CDefinitionManager {typedef CInstantiatedDefInfo Entry; static void keep(){require(&DefinitionAccess::LoadDef);}};
static DefinitionAccess::Entry* table[33];
inline void CDefinitionManager::LoadDef(unsigned long value) const {
    ++defCalls;
    assert(this==defs && value==unsigned(index));
    table[value]->PDef.Object=hasDef ? definition : 0;
}
#else
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long value) const {
    ++defCalls;
    assert(this==defs && value==index);
    CDefPointer<const CDefClassBase> out;
    out.Reset(hasDef ? definition : 0);
    return out;
}
#endif
template<> inline bool CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>* out) const {
    ++subCalls;
    assert(this==definition && IVRefCount==4 && out->Get()==oldTitle);
    if (hasTitle) out->Reset(nextTitle);
    return hasTitle;
}
inline CCharString::CCharString(const char* s,long length):PStringData(0) {
    assert(length==-1);
    if (!strcmp(s,"OPINION_SOURCE_RIVAL_HERO_TITLE")) titleName=this;
    else {assert(!strcmp(s,"CTCOpinionSource")); componentName=this;}
    ++strings;
}
inline CCharString::~CCharString() {
    if (this==titleName) titleName=0;
    else {assert(this==componentName);componentName=0;}
    ++released;
}
#ifdef TITLE_CHAIN
static CTCOpinionSource* component;
inline CTCBase* CThing::AddTC(const CCharString& type,bool replace,const CTCParamsBase* params) {
    assert(this==owner && &type==componentName && !replace && !params);
    ++attaches;return component;
}
inline bool CTCOpinionSource::PushNewSourceDef(const CCharString& name) {
    assert(this==component && &name==titleName);++pushed;return success;
}
#else
inline bool COpinionReactionManager::AttachOpinionSource(CThing& parent,const CCharString& name,CTCOpinionSource** out) const {
    assert(this==manager && &parent==owner && &name==titleName && out);
    ++attaches; *out=0; return success;
}
#endif
int main()
{
    unsigned long player[(sizeof(CTCHero)+3)/4]={0},entity[(sizeof(CThing)+3)/4]={0};
    unsigned long game[(sizeof(CWorld)+3)/4]={0},catalog[(sizeof(CGameDefinitionManager)+3)/4]={0};
    unsigned long opinion[(sizeof(COpinionReactionManager)+3)/4]={0};
    unsigned long current[(sizeof(CHeroTitleDef)+3)/4]={0},prior[(sizeof(CHeroTitleDef)+3)/4]={0};
    unsigned long base[(sizeof(CDefClassBase)+3)/4]={0};
    void* tableSlots[]={0,reinterpret_cast<void*>(&ReleaseTitle)};
    oldTitle=reinterpret_cast<CHeroTitleDef*>(prior);
    nextTitle=reinterpret_cast<CHeroTitleDef*>(current);
    definition=reinterpret_cast<CDefClassBase*>(base);
    owner=reinterpret_cast<CThing*>(entity);
    hero=reinterpret_cast<CTCHero*>(player);
    manager=reinterpret_cast<COpinionReactionManager*>(opinion);
    defs=reinterpret_cast<CGameDefinitionManager*>(catalog);
    world=reinterpret_cast<CWorld*>(game);
    field(player,4,owner); field(game,0x74,manager); field(prior,0,tableSlots);
    Access::services();
    typedef bool (CDefClassBase::*SubQuery)(CDefPointer<const CHeroTitleDef>*) const;
    SubQuery query=&CDefClassBase::GetSubDef<CHeroTitleDef>; require(query);
    { CCharString name("OPINION_SOURCE_RIVAL_HERO_TITLE"); }
#ifdef TITLE_CHAIN
    unsigned long handles[33][(sizeof(DefinitionAccess::Entry)+3)/4]={0};
    for(unsigned j=0;j<33;++j) table[j]=reinterpret_cast<DefinitionAccess::Entry*>(handles[j]);
    field(catalog,0xa4,&table[0]);
    unsigned long storage[(sizeof(CTCOpinionSource)+3)/4]={0};
    component=reinterpret_cast<CTCOpinionSource*>(storage);
    require(&CThing::AddTC);require(&CTCOpinionSource::PushNewSourceDef);
    DefinitionAccess::keep();
#else
    require(&COpinionReactionManager::AttachOpinionSource);
    typedef CDefPointer<const CDefClassBase>(CDefinitionManager::*Lookup)(long) const;
    Lookup get=&CDefinitionManager::GetPDefFromGlobalIndex;require(get);
#endif
    for(unsigned i=0;i<16384;++i) {
        hasDef=(i&1)!=0;hasTitle=(i&2)!=0;success=(i&4)!=0;
        bool special=(i&8)!=0,existing=(i&16)!=0,zero=(i&32)!=0;
        index=(i*13)%33;
        owner->Type=special ? 2 : 3;
        field(entity,0x28,existing ? 1UL<<16 : 0UL);
        definition->IVRefCount=3;oldTitle->IVRefCount=1+(i/64)%4;nextTitle->IVRefCount=2;
        field(player,0x10,15L);field(player,0x14,17L);field(player,0x18,oldTitle);
        long title=zero ? 0 : 1+i%7;
        field(current,0x28,title);
        defCalls=subCalls=worldCalls=attaches=strings=released=destroyed=pushed=0;
        hero->SetTitle(index);
        bool valid=hasDef&&hasTitle;
        bool shouldAttach=valid&&!zero&&!special&&!existing;
        assert(long(hero->GetTitle())==(valid ? title : 0));
        assert(readField<long>(player,0x14)==(valid ? index : 0));
        assert(readField<CHeroTitleDef*>(player,0x18)==(valid ? nextTitle : 0));
        assert(defCalls==1 && subCalls==unsigned(hasDef));
        assert(worldCalls==unsigned(shouldAttach) && attaches==worldCalls);
        assert(!titleName && !componentName && released==strings);
        assert(definition->IVRefCount==3 && nextTitle->IVRefCount==2+unsigned(valid));
        assert(oldTitle->IVRefCount==(i/64)%4 && destroyed==unsigned(!oldTitle->IVRefCount));
#ifdef TITLE_CHAIN
        assert(strings==2*attaches && pushed==attaches);
#else
        assert(strings==attaches);
#endif
    }
    puts("006ca400_TEST PASS 16384 title assignments and releases");
    return 0;
}
