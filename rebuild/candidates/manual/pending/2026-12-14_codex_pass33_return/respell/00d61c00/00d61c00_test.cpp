#define FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CQ_GuildTrainingWillScript.h"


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
typedef NScript::CQ_GuildTrainingWillScript Quest;
inline CScriptBase::~CScriptBase() { sequence=sequence*10+2; }
inline void Quest::RegisterMain() { ++calls; }
inline void Quest::Init() { ++calls; }
inline void Quest::Main() { ++calls; }
inline void Quest::OnPersist(CPersistContext&) { ++calls; }
#ifndef FABLE_TEST_VECTOR_OWNER
namespace std {
template<> inline vector<CScriptThing>::~vector() {
    if (begin()!=end()) abort();
    ++calls;
}
}
#endif
int main() {
    CScriptBase base;
    std::vector<CScriptThing> empty;
    unsigned storage[128]={0};
    unsigned* slots=storage;
    CGameScriptInterfaceBase& game=*reinterpret_cast<CGameScriptInterfaceBase*>(&slots);
    for(unsigned flags=0;flags<256;++flags) {
        Quest* quest=new Quest(0,game);
        calls=sequence=0;
        quest->Quest::RegisterMain();
        quest->Quest::Init();
        quest->Quest::Main();
        quest->Quest::OnPersist(*reinterpret_cast<CPersistContext*>(storage+100));
        if (calls!=4) return 1;
        calls=sequence=0;
        typedef void* (__fastcall *Destroy)(Quest*,void*,unsigned);
        Destroy fn=(*reinterpret_cast<Destroy**>(quest))[0];
        void *result=fn(quest,0,flags);
        if (result!=quest || sequence!=23) return 2;
#ifndef FABLE_TEST_VECTOR_OWNER
        if (calls!=1) return 3;
#endif
        if (!(flags&1)) ::operator delete(result);
    }
    printf("00d61c00_TEST PASS 256 deletion flags\n");
    return 0;
}
