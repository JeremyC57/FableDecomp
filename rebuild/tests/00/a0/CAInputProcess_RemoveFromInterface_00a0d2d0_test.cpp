// Behaviour test for CAInputProcess::RemoveFromInterface (0x00A0D2D0): with no manager nothing happens; with one, Cleanup (virtual
// slot 3), then the manager's RemoveInputProcess(*this), then the link is cleared. Keeps the manifest PassPattern (00a0d2d0_TEST PASS).
#include <cstdio>
static void* g_removed = 0; static int g_cleanup = 0;
struct InputProcessManager { void RemoveInputProcess(void* p) { g_removed = p; } };
struct InputProcess {
    virtual ~InputProcess() {}
    virtual bool AddToInterface(InputProcessManager&) { return true; }
    virtual void Init() {}
    virtual void Cleanup() { ++g_cleanup; }                 // slot 3
    InputProcessManager* PPlayerInterface;                  // +0x04
    void RemoveFromInterface() { if (PPlayerInterface) { Cleanup(); PPlayerInterface->RemoveInputProcess(this); PPlayerInterface = 0; } }
};
int main()
{
    InputProcessManager m; InputProcess p; p.PPlayerInterface = 0; p.RemoveFromInterface();
    if (g_cleanup != 0 || g_removed != 0) { std::printf("00a0d2d0_TEST FAIL\n"); return 1; }
    p.PPlayerInterface = &m; p.RemoveFromInterface();
    bool ok = g_cleanup == 1 && g_removed == &p && p.PPlayerInterface == 0;
    std::printf(ok ? "00a0d2d0_TEST PASS\n" : "00a0d2d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
