#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_HauntedHouseScript.h"
struct BindingProbe;
#define protected protected: friend struct BindingProbe; protected
#include "engine/CEntityScriptBinding.h"
#undef protected
static int strings;
static const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}

typedef NScript::CV_HauntedHouseScript Parent;
typedef CEntityScriptBinding<Parent> Binding;
template<> Binding::CEntityScriptBinding(const CCharString&, Parent*, TAllocFunc, unsigned long);
template<> inline CCountedPointer<CActiveEntityScriptBase> Binding::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64){abort();}
struct BindingProbe {
    static void retain(Binding* b=0, const CScriptThing* t=0) {if(b)b->Binding::CreateActiveEntityScript(*t,0);}
};
static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL create(Parent&,CScriptDataBase*,const CScriptThing&){abort();}
static union Storage { double align; unsigned char bytes[sizeof(Parent)]; } parents[2];
int main(){
    BindingProbe::retain();
    for(int i=0;i<32;++i){
        Parent* parent=reinterpret_cast<Parent*>(parents[i&1].bytes);
        const char* k=i&2 ? "HHUndead":"M_UndeadHere";
        CCharString name(k), control(name);
        Binding::TAllocFunc fn=(i&4) ? &create : 0;
        unsigned long flags=(i>>3)*0x55555555UL;
        {
            Binding target(name,parent,fn,flags);
            CEntityScriptBindingBase& base=target;
            assert(text(base.GetEntityScriptName())==k && &base.GetEntityScriptName()!=&name);
            assert(target.PParentScript==parent && target.ClassAllocFunc==fn);
            assert(target.Flags==flags && target.ClassAllocValid && strings==3);
        }
        assert(strings==2);
    }
    assert(!strings);
    puts("00e95390_TEST PASS 32 binding constructions");
    return 0;
}
