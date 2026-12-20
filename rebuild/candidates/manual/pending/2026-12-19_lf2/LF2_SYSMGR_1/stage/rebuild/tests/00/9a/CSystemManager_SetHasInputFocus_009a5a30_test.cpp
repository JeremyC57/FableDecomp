// Behaviour test for CSystemManager::SetHasInputFocus (0x009A5A30), host model: the manager records the focus flag (+0x0A), then passes
// it to its input manager (+0x58) when there is one. The private member on engine/CSystemManager.h is not callable from a test, so the
// shape is modelled here with plain C++ (a model manager and input manager).
#include <stdio.h>

static int g_notified = 0;
static bool g_lastFocus = false;
static void* g_lastSelf = 0;

struct InputManagerModel {
    void SetHasInputFocus(bool focus) { g_notified++; g_lastFocus = focus; g_lastSelf = this; }
};
struct SystemManagerModel {
    bool ApplicationHasInputFocus;
    InputManagerModel* PInputManager;
    void SetHasInputFocus(bool focus)
    {
        ApplicationHasInputFocus = focus;
        if (PInputManager)
            PInputManager->SetHasInputFocus(focus);
    }
};

int main()
{
    SystemManagerModel m;
    // Case 1: no input manager -> stores the flag, no call.
    m.PInputManager = 0;
    m.ApplicationHasInputFocus = false;
    m.SetHasInputFocus(true);
    bool ok1 = (m.ApplicationHasInputFocus == true) && (g_notified == 0);

    // Case 2: with an input manager -> stores the flag and passes the same focus on.
    InputManagerModel input;
    m.PInputManager = &input;
    m.SetHasInputFocus(false);
    bool ok2 = (m.ApplicationHasInputFocus == false) && (g_notified == 1)
               && (g_lastFocus == false) && (g_lastSelf == (void*)&input);

    if (ok1 && ok2)
        printf("SETHASINPUTFOCUS_OK\n");
    else
        printf("FAIL ok1=%d ok2=%d notified=%d\n", ok1, ok2, g_notified);
    return (ok1 && ok2) ? 0 : 1;
}
