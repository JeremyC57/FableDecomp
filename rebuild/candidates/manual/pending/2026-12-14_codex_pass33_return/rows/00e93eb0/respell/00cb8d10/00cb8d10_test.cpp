#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"
static int strings;
static const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CASuspendableProcess::CASuspendableProcess(bool,long,float){}
inline CASuspendableProcess::~CASuspendableProcess(){}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b,long l,float f):CASuspendableProcess(b,l,f){}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(){}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess(){abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess(){abort();}
inline void CSuspendableProcessMicrothread::Restart(){abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& n,unsigned long i)
    :CSuspendableProcessMicrothread(false,0,0),ID(i),Name(n),AssociatedRegionName(""){}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}
static int released;
struct Task: CSpawnedFuncBase {
    Task(const CCharString& name,unsigned long id):CSpawnedFuncBase(name,id){}
    virtual ~Task(){++released;}
};

int main(){
    typedef CCountedPointer<CSpawnedFuncBase> Owner;
    for(int i=0;i<32;++i){
        CCharString key("CheckRegionLeaving");
        Owner::DeleteData(0);
        assert(released==i);
        Owner::DeleteData(new Task(key,i));
        assert(released==i+1 && strings==1);
    }
    assert(!strings);
    puts("00cb8d10_TEST PASS 64 null and dynamic deletes");
    return 0;
}
