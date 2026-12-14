#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CQ_BountyHuntScript.h"

#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;

#include <stdio.h>
#include <stdlib.h>
static int sequence, calls;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() { sequence=sequence*10+3; }
inline CScriptBase::CScriptBase() {}
typedef NScript::CQ_BountyHuntScript Quest;
inline CCharString::CCharString() {}
inline CCharString::~CCharString() {}
inline void Quest::RegisterMain() { ++calls; }
inline void Quest::Init() { ++calls; }
inline void Quest::Main() { ++calls; }
inline void Quest::OnPersist(CPersistContext&) { ++calls; }

CGameScriptInterfaceBase* pDSTGame;
static unsigned registered;
static long __fastcall registerTimer(CGameScriptInterfaceBase* game, void*) {
    if (game!=pDSTGame) abort();
    return ++registered;
}
inline CTimer::~CTimer() { sequence=sequence*10+1; }
#ifndef FABLE_TEST_VECTOR_OWNER
namespace std {
template<> inline vector<Quest::TeleportData>::~vector() {
    if (begin()!=end()) abort();
    ++calls;
}
}
#endif
int main() {
    CCharString anchor;
    CScriptBase base;
    std::vector<Quest::TeleportData> empty;
    unsigned storage[128]={0};
    unsigned* slots=storage;
    CGameScriptInterfaceBase& game=*reinterpret_cast<CGameScriptInterfaceBase*>(&slots);
    pDSTGame=&game;
    storage[87]=reinterpret_cast<unsigned>(&registerTimer);
    CTimer timer;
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
        if (result!=quest || sequence!=13) return 2;
#ifndef FABLE_TEST_VECTOR_OWNER
        if (calls!=1) return 3;
#endif
        if (!(flags&1)) ::operator delete(result);
    }
    if (registered!=257) return 4;
    printf("00d1cbd0_TEST PASS 256 deletion flags\n");
    return 0;
}
