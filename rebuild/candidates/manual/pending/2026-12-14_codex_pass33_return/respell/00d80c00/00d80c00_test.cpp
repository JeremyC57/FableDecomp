#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CQ_HeroSoulsArenaScript.h"

#include <stdio.h>
#include <stdlib.h>
typedef NScript::CQ_HeroSoulsArenaScript Quest;
static int sequence, calls;
inline CTimer::CTimer() {}
inline CTimer::~CTimer() { sequence=sequence*10+1; }
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CScriptBase::CScriptBase() {}
inline CScriptBase::~CScriptBase() { sequence=sequence*10+2; }
inline void CScriptBase::RegisterMain() { abort(); }
inline void CScriptBase::Main() { abort(); }
inline void CScriptBase::Init() { abort(); }
inline void CScriptBase::OnPersist(CPersistContext&) { abort(); }
inline void Quest::RegisterMain() { ++calls; }
inline void Quest::Init() { ++calls; }
inline void Quest::Main() { ++calls; }
inline void Quest::OnPersist(CPersistContext&) { ++calls; }
int main()
{
    CScriptBase base;
    CTimer timer;
    unsigned storage[16] = {0};
    CGameScriptInterfaceBase& game = *reinterpret_cast<CGameScriptInterfaceBase*>(storage);
    for(unsigned flags=0; flags<256; ++flags) {
        Quest* quest = new Quest(0,game);
        quest->Quest::RegisterMain();
        quest->Quest::Init();
        quest->Quest::Main();
        quest->Quest::OnPersist(*reinterpret_cast<CPersistContext*>(storage));
        if (calls!=4) return 1;
        calls=sequence=0;
        // Call the compiler's actual slot. ECX is this and flags is on the stack.
        typedef void* (__fastcall *Destroy)(Quest*, void*, unsigned);
        Destroy fn=(*reinterpret_cast<Destroy**>(quest))[0];
        void* result=fn(quest,0,flags);
        if (result!=quest || sequence!=12 || calls!=0) return 2;
        if ((flags&1)==0) ::operator delete(result);
    }
    printf("00d80c00_TEST PASS 256 flags, timer then base\n");
    return 0;
}
