// Test for 0x0122aeb0: the CScriptDefinitionManager::PClass initializer / atexit pair (one TU on the shared headers). The test links the row
//   object, which defines PClass and both compiler functions; the test only declares PClass (shared header) and never defines it.
// Case 1 (0x01224CD0, _$E1): PClass is zero when main starts (no ctor code; the static is zero-initialised), and _$E1 has registered
//   _$E2 with atexit: the row's own destructor runs after main returns.
// Case 2 (0x0122AEB0, _$E2): main gives PClass the last reference to a block; at exit the row's inline ~CCountedPointer decrements it to
//   0 and calls DeleteFunc(Data) once (the callback checks the count and the argument and prints the result), then frees the block.
// PClass is a protected static: reached through a derived class's static member (as Codex's 0x00CD3F40 test does).
#include <cstdio>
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
class PClassAccess : public CScriptDefinitionManager {
public:
    static CCountedPointer<CScriptDefinitionManager>& Get() { return PClass; }
};
static int g_ok = 1;
static long g_token = 0;
static CCPPointerInfo* g_block = 0;
static void FABLE_FASTCALL CountDelete(void* data)
{
    // runs inside the row's _$E2 at exit, after the decrement and before the block is freed
    int ok = g_ok && data == &g_token && g_block->RefCount == 0 && PClassAccess::Get().Info == g_block;
    std::printf(ok ? "0122aeb0_TEST PASS\n" : "0122aeb0_TEST FAIL\n");
    std::fflush(stdout);
}
int main()
{
    CCountedPointer<CScriptDefinitionManager>& p = PClassAccess::Get();
    if (p.Data != 0 || p.Info != 0) g_ok = 0;
    g_block = new CCPPointerInfo(1, CountDelete, &g_token);
    p.Data = (CScriptDefinitionManager*)&g_token; p.Info = g_block;
    return 0;
}
