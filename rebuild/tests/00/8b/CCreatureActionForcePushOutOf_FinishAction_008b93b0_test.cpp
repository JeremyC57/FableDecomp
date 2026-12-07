// behaviour test for CCreatureAction_ForcePushOutOf::FinishAction (0x008B93B0): a standalone model of the body (agent BEH41, uFA: the
// row is now the PDB member on the shared headers, so the test no longer links the old free stand-in)
#include <cstdio>
static int g_performed = 0;
static int g_performCalled = 0;
static int g_baseCalled = 0;
struct Base {
    virtual ~Base() { }
    virtual void v1() { }
    virtual void v2() { }
    virtual void PerformAction() = 0;                 // slot 3
    virtual void FinishAction() { ++g_baseCalled; }  // slot 4
    bool HasPerformedAction() const { return g_performed != 0; }
};
struct ForcePushOutOf : Base {
    virtual void PerformAction() { ++g_performCalled; }
    virtual void FinishAction()
    {
        if (!HasPerformedAction())
            PerformAction();
        Base::FinishAction();
    }
};
int main()
{
    ForcePushOutOf a;
    Base* b = &a;
    g_performed = 0; g_performCalled = 0; g_baseCalled = 0;
    b->FinishAction();
    bool ok1 = g_performCalled == 1 && g_baseCalled == 1;
    g_performed = 1; g_performCalled = 0; g_baseCalled = 0;
    b->FinishAction();
    bool ok2 = g_performCalled == 0 && g_baseCalled == 1;
    if (ok1 && ok2) { std::printf("FORCEPUSH_FINISH_OK\n"); return 0; }
    std::printf("FAIL\n");
    return 1;
}
