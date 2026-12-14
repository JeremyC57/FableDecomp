#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef FABLE_TEST_INTEGRATION
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#endif
#define FABLE_RETAIL_OPINION_SELECTION_PASS30
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_CTOR
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/EOpinionDeedType.h"
#include "engine/COpinionReactionManagerDef.h"
class CTCCreatureOpinionOfHero; class COpinionSet; class CTCOpinionSource;
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"

template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* ptr(){ return reinterpret_cast<T*>(data); }
};
static Image<CGameDefinitionManager> database;
static Image<COpinionReactionManagerDef> incoming;
typedef CDefPointer<const COpinionReactionManagerDef> Handle;
static int requests, loads, releases, liveStrings;
static const CCharString* key;
static bool present, preflight;
static const CDefinitionManager* manager(){return database.ptr();}
static unsigned& word(void* p,int n){
    return *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(p)+n);
}
static void store(void* p,int n,void* value){
    memcpy(static_cast<unsigned char*>(p)+n,&value,4);
}
static void* entries[2];
static unsigned entry[4];
static void prepare(){
    entries[1]=entry;
    store(entry,12,incoming.ptr());
    store(database.data,0xa4,entries);
    requests=loads=releases=0;
}
inline CCharString::CCharString(const char* text,long n):PStringData(0) {
    assert(n==-1 && strcmp(text,"OPINION_REACTION_MANAGER_INSTANCE")==0);
    if(!liveStrings++)key=this;
}
inline CCharString::~CCharString() { assert(liveStrings>0); if(!--liveStrings)assert(this==key); }
static void checkQuery(const CDefinitionManager* self,const CCharString& name){
    assert(self==manager() && &name==key && liveStrings==1);
    assert(requests++==0);
}
#ifdef FABLE_TEST_INTEGRATION
inline long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const {
    checkQuery(this,name);
    if(preflight && present)LoadDef(1);
    return present?1:0;
}
inline void CDefinitionManager::LoadDef(unsigned long id) const {
    assert(this==manager() && id==1 && present && requests==1 && loads++==0);
}
#else

inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const {
    checkQuery(this,name);
    CDefPointer<const CDefClassBase> answer;
    if(present){
        ++word(incoming.data,4);
        store(&answer,0,incoming.ptr());
    }
    return answer;
}
#endif
static Image<COpinionReactionManagerDef> previous;
static void FABLE_FASTCALL releaseOld(void* self,void*){
    assert(self==previous.ptr() && word(self,4)==0 && !releases++);
}
int main(){
    CCharString name("OPINION_REACTION_MANAGER_INSTANCE");
    prepare();
#ifdef FABLE_TEST_INTEGRATION
    preflight=present=true;
    assert(manager()->GetDefGlobalIndexFromName(name)==1 && loads==1);
    preflight=false;
#else
    present=false;
    assert(manager()->GetPDefFromInstantiationName(name).IsNull());
#endif
    void* table[2]={0,reinterpret_cast<void*>(&releaseOld)};
    store(previous.data,0,table);
    for(unsigned i=0;i<4096;++i){
        prepare();
        present=(i&1)!=0;
        int state=(i>>1)%3;
        unsigned base=1+(i>>4)%17;
        unsigned prior=1+(i>>3)%11;
        word(incoming.data,4)=base;
        word(previous.data,4)=prior;
        COpinionReactionManagerDef* old=state==1?previous.ptr():state==2?incoming.ptr():0;
        if(state==2)++word(incoming.data,4);
        {
            Handle out;
            store(&out,0,old);
            assert(manager()->GetDef(name,&out)==present);
            assert(requests==1 && out.Get()==(present?incoming.ptr():old));
            assert(word(incoming.data,4)==base+(present || state==2));
            assert(word(previous.data,4)==prior-(present && state==1));
            assert(releases==(present && state==1 && prior==1));
#ifdef FABLE_TEST_INTEGRATION
            assert(loads==(present?1:0));
#endif
        }
        assert(word(incoming.data,4)==base && word(previous.data,4)==prior-(state==1));
        assert(releases==(state==1 && prior==1));
    }
    puts("00701c90_TEST PASS 4096 definition lookup cases");
    return 0;
}
