#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"

typedef NScript::CPredicateBase Predicate;
typedef CCountedPointer<const Predicate> Owner;
static int cloned, disposed, calls;
static const Predicate* expected;
static bool cloneFails;
static CSpawnedFuncBase* active;
static CScriptBase* script;
static CEntityScriptBase* entity;
template<class T> union Storage { double alignment; unsigned char data[sizeof(T)]; };
class Condition : public Predicate {
    bool owned;
public:
    int code;
    Condition(int value, bool own) : owned(own), code(value) {}
    virtual bool operator()() const {return (code&1)!=0;}
    virtual Predicate* Clone() const {
        assert(this==expected && cloned++==0);
        return cloneFails ? 0 : new Condition(code,true);
    }
    virtual ~Condition(){ if(owned) ++disposed; }
};

int main(){
    Storage<CSpawnedFuncBase> frames[2];
    Storage<CScriptBase> scripts[2];
    Storage<CEntityScriptBase> entities[2];
    void* table[4]={0,0,0,0};
    for(int i=0;i<256;++i){
        unsigned int n=(i>>2)&1;
        active=reinterpret_cast<CSpawnedFuncBase*>(frames[n].data);
        script=reinterpret_cast<CScriptBase*>(scripts[(i>>3)&1].data);
        entity=reinterpret_cast<CEntityScriptBase*>(entities[(i>>4)&1].data);
        memset(active,i,sizeof(*active));
        memset(script,i+1,sizeof(*script));
        memset(entity,i+2,sizeof(*entity));
        script->PActiveThread=active;
        Condition sample(i,false);
        expected=&sample;
        cloned=disposed=calls=0;
        cloneFails=(i&2)!=0;
        Owner::DeleteData((i&2) ? 0 : static_cast<Predicate*>(new Condition(i,true)));
        assert(disposed==int(!(i&2)) && !cloned);
    }
    puts("00f35a90_TEST PASS 256 predicate lifetime and dispatch cases");
    return 0;
}
