// Test for 0x00CD3F40 CScriptDefinitionManager::Set (Codex pass 32 test; C32X port: one line added, FABLE_TEST_LINK_SUBJECT, so the
//   test links the row object instead of compiling its own Set; the verifier links the test with the row object only).
// Reset<CScriptDefinitionManager> is out of line in retail (0x00CD43A0): the test specialises it to record its receiver and argument.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CScriptDefinitionManager.h"

CCountedPointer<CScriptDefinitionManager> CScriptDefinitionManager::PClass;

class ManagerTestAccess : public CScriptDefinitionManager {
public:
    static CCountedPointer<CScriptDefinitionManager>* Storage() { return &PClass; }
};

static int calls;
static CScriptDefinitionManager* lastArgument;
static CCountedPointer<CScriptDefinitionManager>* lastReceiver;

template <>
void CCountedPointer<CScriptDefinitionManager>::Reset(CScriptDefinitionManager* data)
{
    ++calls;
    lastArgument = data;
    lastReceiver = this;
}

#ifndef FABLE_TEST_LINK_SUBJECT
void __fastcall CScriptDefinitionManager::Set(CScriptDefinitionManager* c)
{
    PClass.Reset(c);
}
#endif

int main()
{
    // Set only forwards the pointer. Use aligned storage as a unique argument token.
    long token = 0;
    CScriptDefinitionManager* manager = reinterpret_cast<CScriptDefinitionManager*>(&token);
    CScriptDefinitionManager::Set(manager);
    if (calls != 1 || lastReceiver != ManagerTestAccess::Storage() || lastArgument != manager)
        return 1;
    CScriptDefinitionManager::Set(0);
    if (calls != 2 || lastReceiver != ManagerTestAccess::Storage() || lastArgument != 0)
        return 1;
    puts("00cd3f40_TEST PASS");
    return 0;
}
