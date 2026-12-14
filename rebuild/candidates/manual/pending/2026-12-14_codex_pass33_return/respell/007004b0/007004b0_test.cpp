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

template<> inline bool CDefinitionManager::GetDef<COpinionReactionManagerDef>(const CCharString& name,Handle* out) const {
    checkQuery(this,name);
    assert(out->IsNull());
    ++word(incoming.data,4);
    store(out,0,incoming.ptr());
    return true;
}
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){ assert(!PData); }
#endif
struct Node{
    unsigned color;
    Node *parent,*left,*right;
    int index;
    unsigned value;
};
static Node trees[7][80];
static Image<CWorld> world;
static Image<COpinionReactionManager> result;
static unsigned expected[7][79];
static Node* branch(Node* data,int len,Node* parent){
    if(!len)return 0;
    int mid=len/2;
    Node* p=data+mid;
    p->parent=parent;
    p->left=branch(data,mid,p);
    p->right=branch(p+1,len-mid-1,p);
    return p;
}
static void generate(unsigned seed,int column){
    unsigned offsets[]={0x48,0x54,0x60,0x78,0x84,0x90,0x9c};
    Node* h=trees[column];
    int count=0;
    for(int i=0;i<79;++i){
        unsigned k=seed ^ (column*541 + i*97);
        expected[column][i]=column==0?18:0;
        if(seed%8==0 || (seed%8!=1 && k%7 < (seed>>3)%7))continue;
        Node* p=h+(++count);
        p->index=i;
        if(column==2){
            float value=(static_cast<int>(k%321)-160)*0.25f;
            memcpy(&p->value,&value,4);
            expected[column][i]=static_cast<long>(value);
        } else {
            p->value=column==0?k%18:column==1?k%4:(k>>column)&1;
            expected[column][i]=p->value;
        }
    }
    h->parent=branch(h+1,count,h);
    h->left=count?h+1:h;
    h->right=h+count;
    store(incoming.data,offsets[column],h);
    word(incoming.data,offsets[column]+4)=count;
}
static void clearList(int offset){
    void** head=reinterpret_cast<void**>(word(result.data,offset));
    assert(head && head[0]==head && head[1]==head);
    free(head);
}
int main(){
    present=true;
    prepare();
    const CCharString* original=key;
    {
        CCharString check("OPINION_REACTION_MANAGER_INSTANCE");
        assert(liveStrings==2 && original==key);
    }
    assert(liveStrings==1 && original==key);
#ifdef FABLE_TEST_INTEGRATION
    preflight=true;
    assert(manager()->GetDefGlobalIndexFromName(*key)==1 && loads==1);
    preflight=false;
#else
    {
        CBaseIntelligentPointer pointer;
        Handle handle;
        word(incoming.data,4)=3;
        assert(manager()->GetDef(*key,&handle) && word(incoming.data,4)==4);
    }
    assert(word(incoming.data,4)==3);
#endif
    store(world.data,0x10,database.ptr());
    for(unsigned n=0;n<1024;++n){
        prepare();
        for(int k=0;k<7;++k)generate(n,k);
        word(incoming.data,4)=5;
        unsigned char* b=result.data;
        memset(b,0xa5,sizeof(result.data));
        new(b) COpinionReactionManager(*world.ptr());
        assert(requests==1);
#ifdef FABLE_TEST_INTEGRATION
        assert(loads==1);
#endif
        assert(word(b,0)==reinterpret_cast<unsigned>(incoming.ptr()) && word(incoming.data,4)==6);
        assert(word(b,4)==reinterpret_cast<unsigned>(world.ptr()));
        for(int i=0;i<79;++i){
            assert(b[i+8]==0xa5);
            assert(word(b,0x5c+4*i)==expected[0][i]);
            assert(word(b,0x198+4*i)==expected[1][i]);
            assert(word(b,0x2d4+4*i)==expected[2][i]);
            for(int j=0;j<4;++j)assert(b[0x410+79*j+i]==expected[3+j][i]);
            assert(b[0x554+i]==(i<18));
        }
        assert(b[0x54c]==0 && !word(b,0x550));
        for(int t=0;t<92;++t)assert(!word(b,0x5a4+4*t));
        assert(word(b,0x714) && word(b,0x720) && word(b,0x714)!=word(b,0x720));
        assert(!word(b,0x718) && !word(b,0x724));
        clearList(0x58);
        clearList(0x71c);
        reinterpret_cast<Handle*>(b)->~Handle();
        assert(word(incoming.data,4)==5);
    }
    puts("007004b0_TEST PASS 1024 manager initializations");
    return 0;
}
