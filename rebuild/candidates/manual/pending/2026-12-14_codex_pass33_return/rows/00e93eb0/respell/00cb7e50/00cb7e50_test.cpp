#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CScriptBase.h"

#define FABLE_RETAIL_SUSPENDABLE_PROCESS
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

inline const CCharString& CCharString::operator=(const CCharString& x){PStringData=x.PStringData;return *this;}
typedef CCountedPointer<CSpawnedFuncBase> Owner;
typedef std::list<Owner> Threads;
static union {double align;unsigned char storage[sizeof(CScriptBase)];} script;
int main(){
    { CCharString a("region"), b(""); b=a; assert(text(b)==text(a)); }
    CScriptBase* subject=reinterpret_cast<CScriptBase*>(script.storage);
    for(int pass=0;pass<32;++pass) {
        Threads* tasks=new(&subject->Threads) Threads;
        int before=released;
        for(int i=0;i<pass;++i) {
            CCharString key("CheckRegionLeaving");
            CCharString region(i&1 ? "HauntedHouse":"");
            Task* task=new Task(key,pass*100+i);
            subject->AddSpawnedFunction(task,region);
            assert(text(task->Name)==text(key) && text(task->AssociatedRegionName)==text(region));
            int k=0;
            for(Threads::iterator it=tasks->begin();it!=tasks->end();++it,++k){
                assert((*it).Get()->ID==pass*100+k && (*it).GetReferenceCount()==1);
                assert(!strcmp(text((*it).Get()->AssociatedRegionName),k&1 ? "HauntedHouse":""));
                if(k==i)assert((*it).Get()==task);
            }
            assert(k==i+1 && before==released);
        }
        tasks->~Threads();
        assert(!strings && released==before+pass);
    }
    puts("00cb7e50_TEST PASS 496 region associations and ordered thread releases");
    return 0;
}
