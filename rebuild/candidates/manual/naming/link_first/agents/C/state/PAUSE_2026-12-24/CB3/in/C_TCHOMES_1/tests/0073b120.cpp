// Test for 0x0073B120 CTCCreatureModeManager::InitialActivate: it calls SetupInitialMode once, on the same object. The row's own source is compiled in.
#include <stdio.h>
#include "../src/compiled/00/73/CTCCreatureModeManager_InitialActivate_0073b120.cpp"
static int calls = 0;
static void* called_on = 0;
void CTCCreatureModeManager::SetupInitialMode() { ++calls; called_on = this; }
struct Caller : CTCCreatureModeManager {   // InitialActivate is protected; the call is not a virtual one, so no class table is needed
    void Run() { CTCCreatureModeManager::InitialActivate(); }
};
int main()
{
    void* storage[16] = { 0 };
    ((Caller*)storage)->Run();
    if (calls != 1 || called_on != (void*)storage) { printf("FAIL_0073b120\n"); return 1; }
    printf("PASS_0073b120\n");
    return 0;
}
