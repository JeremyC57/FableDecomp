// Test for 0x0073B110 CTCCreatureModeManager::OnCreate: it calls SetupDefaultMode once, on the same object. The row's own source is compiled in.
#include <stdio.h>
#include "../src/compiled/00/73/CTCCreatureModeManager_OnCreate_0073b110.cpp"
static int calls = 0;
static void* called_on = 0;
void CTCCreatureModeManager::SetupDefaultMode() { ++calls; called_on = this; }
struct Caller : CTCCreatureModeManager {   // OnCreate is protected; the call is not a virtual one, so no class table is needed
    void Run() { CTCCreatureModeManager::OnCreate(); }
};
int main()
{
    void* storage[16] = { 0 };
    ((Caller*)storage)->Run();
    if (calls != 1 || called_on != (void*)storage) { printf("FAIL_0073b110\n"); return 1; }
    printf("PASS_0073b110\n");
    return 0;
}
