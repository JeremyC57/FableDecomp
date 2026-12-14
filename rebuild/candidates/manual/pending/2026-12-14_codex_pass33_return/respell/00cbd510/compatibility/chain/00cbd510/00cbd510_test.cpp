#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
struct VectorStorage;
#define protected protected: friend struct ::VectorStorage; protected
#include "engine/CScriptBase.h"
#undef protected


#include <stdio.h>
#include <stdlib.h>
static int sequence, calls;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() { sequence=sequence*10+3; }
inline CScriptBase::CScriptBase() {}
inline void CScriptBase::RegisterMain() { abort(); }
inline void CScriptBase::Main() { abort(); }
inline void CScriptBase::Init() { abort(); }
inline void CScriptBase::OnPersist(CPersistContext&) { abort(); }

struct VectorStorage {
    template<class T>
    static T* populate(std::vector<T>& v,unsigned count) {
        if (count==0) return 0;
        v._M_start=static_cast<T*>(malloc(count*sizeof(T)));
        if (!v._M_start) abort();
        v._M_finish=v._M_start;
        v._M_end_of_storage._M_data=v._M_start+count;
        while (v._M_finish!=v._M_end_of_storage._M_data) {
            new(v._M_finish) T();
            ++v._M_finish;
        }
        return v._M_start;
    }
};
static unsigned strings, active, bindings, threads;
inline CCharString::CCharString() {}
inline CCharString::~CCharString() { ++strings; }
static void __fastcall destroy(void* p) { ++*static_cast<unsigned*>(p); }
template<class T>
static void track(CCountedPointer<T>& item,unsigned& counter) {
    item.Info=new CCPPointerInfo(1,destroy,&counter);
}
static void fill(CScriptBase& s,unsigned a,unsigned b,unsigned c,unsigned t) {
    typedef std::pair<unsigned __int64,CCountedPointer<CActiveEntityScriptBase> > Active;
    typedef std::pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > Binding;
    typedef std::pair<unsigned __int64,NScript::CRuntimeScriptedEntityPersist::CPersistInfo> Saved;
    Active* entities=VectorStorage::populate<Active>(s.EntityScripts,a);
    Binding* names=VectorStorage::populate<Binding>(s.EntityScriptBindings,b);
    VectorStorage::populate<Saved>(s.RuntimeScriptedEntityPersist.PersistScripts,c);
    for (unsigned i=0;i<a;++i) track(entities[i].second,active);
    for (unsigned j=0;j<b;++j) track(names[j].second,bindings);
    for (unsigned k=0;k<t;++k) {
        CCountedPointer<CSpawnedFuncBase> thread;
        s.Threads.push_back(thread);
        track(s.Threads.back(),threads);
    }
}
int main() {
    for (unsigned i=0;i<4096;++i) {
        unsigned a=i&7, b=i>>3&7, c=i>>6&7, t=i>>9&7;
        {
            CScriptBase subject;
            subject.Threads.clear();
            { CCharString empty; }
            fill(subject,a,b,c,t);
            strings=active=bindings=threads=sequence=0;
        }
        if (strings!=b+c || active!=a || bindings!=b || threads!=t || sequence!=3) return 1;
    }
    puts("00cbd510_TEST PASS 4096 combinations of four containers");
    return 0;
}
