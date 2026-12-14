#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include <stdio.h>
#include <string.h>

namespace {
template<class T> union Image { double align; unsigned char data[sizeof(T)]; };
}

int main()
{
    Image<CScriptBase> script;
    Image<CSpawnedFuncBase> frame;
    for (int i=0; i<8192; ++i) {
        memset(script.data,i>>4,sizeof(script));
        memset(frame.data,i>>5,sizeof(frame));
        CScriptBase* owner = reinterpret_cast<CScriptBase*>(script.data);
        CSpawnedFuncBase* active = reinterpret_cast<CSpawnedFuncBase*>(frame.data);
        active->Running=(i&1)!=0;
        active->StopRunning=(i&2)!=0;
        active->TerminateUsingExceptions=(i&4)!=0;
        owner->PActiveThread = (i&8) ? active : 0;
        Image<CScriptBase> before = script;
        Image<CSpawnedFuncBase> saved = frame;
        if (owner->IsActiveThreadTerminating() != ((i&10)==10)) return 1;
        if (memcmp(before.data,script.data,sizeof(script)) || memcmp(saved.data,frame.data,sizeof(frame))) return 2;
    }
    puts("00cb7940_TEST PASS");
    return 0;
}
