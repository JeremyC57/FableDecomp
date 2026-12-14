#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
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
static CScriptBase* FABLE_FASTCALL parent(CEntityScriptBase* object,void*)
{
    assert(object==entity);
    return script;
}
#ifndef FABLE_TEST_CHAIN
void CScriptBase::SetPredicate(const Predicate& predicate)
{
    assert(this==script && &predicate==expected && !calls++);
}
#endif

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
        table[3]=reinterpret_cast<void*>(parent);
        *reinterpret_cast<void***>(entity)=table;

        Owner* ptr=new(&active->PPredicate) Owner;
        bool prior=(i&32)!=0, shared=prior && (i&64)!=0;
        if(prior){
            Condition* old=new Condition(-1,true);
            ptr->Data=old;
            ptr->Info=new CCPPointerInfo(1,Owner::DeleteData,old);
        }
        Owner backup;
        if(shared) backup=*ptr;
        unsigned char before[sizeof(CSpawnedFuncBase)];
        memcpy(before,active,sizeof(before));
        entity->SetPredicate(sample);
#ifndef FABLE_TEST_CHAIN
        assert(calls==1 && !disposed && !cloned && !memcmp(before,active,sizeof(before)));
        ptr->~Owner();
        backup=Owner();
        assert(disposed==int(prior));
#else
        assert(cloned==1);

        assert(!memcmp(before,active,0x2c));
        assert(disposed==int(prior && !shared));
        if(shared) assert(backup.GetReferenceCount()==1 && static_cast<const Condition*>(backup.Get())->code==-1);
        if(cloneFails) assert(!ptr->Get() && !ptr->Info);
        else {
            assert(ptr->Get() && ptr->Get()!=expected && ptr->GetReferenceCount()==1);
            assert(ptr->Info->DeleteFunc==Owner::DeleteData && ptr->Info->Data==ptr->Data);
            assert(static_cast<const Condition*>(ptr->Get())->code==i && (*ptr->Get())()==bool(i&1));
        }
        ptr->~Owner();
        backup=Owner();
        assert(disposed==int(prior)+int(!cloneFails));
#endif
    }
    puts("00f35b10_TEST PASS 256 predicate lifetime and dispatch cases");
    return 0;
}
