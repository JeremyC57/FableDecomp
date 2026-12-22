// Behaviour test for NProgressDisplay::IsActive (0x009E9FB0): the answer of slot 6 of the installed display, false without one.
#include <stdio.h>
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"
namespace NProgressDisplay { CCountedPointer<CAProgressDisplay> PProgressDisplay; bool __fastcall IsActive(); }
#ifndef FABLE_TEST_LINK_SUBJECT
#include "../src/compiled/00/9e/global_IsActive_009e9fb0.cpp"
#endif

class CTestDisplay : public CAProgressDisplay {
public:
    int Calls[7]; bool First, Second, Active;
    CTestDisplay() { for (int i = 0; i < 7; ++i) Calls[i] = 0; First = Second = Active = false; }
    virtual void StartProgress(bool, bool, bool, bool, bool, bool) { ++Calls[1]; }
    virtual void StopProgress(bool a, bool b) { ++Calls[2]; First = a; Second = b; }
    virtual void DisplayProgress(const CCharString&, float, bool, bool) { ++Calls[3]; }
    virtual void InitialiseTextures(bool, bool) { ++Calls[4]; }
    virtual void SetToDisplayText(bool) { ++Calls[5]; }
    virtual bool IsActive() const { ++const_cast<CTestDisplay*>(this)->Calls[6]; return Active; }
    int Total() const { int n = 0; for (int i = 0; i < 7; ++i) n += Calls[i]; return n; }
};

int main()
{
    using namespace NProgressDisplay;
    if (IsActive()) { printf("009e9fb0_TEST FAIL\n"); return 1; }
    CTestDisplay display;
    PProgressDisplay.Data = &display;
    display.Active = true;
    if (!IsActive() || display.Calls[6] != 1 || display.Total() != 1) { printf("009e9fb0_TEST FAIL\n"); return 1; }
    display.Active = false;
    if (IsActive() || display.Calls[6] != 2 || display.Total() != 2) { printf("009e9fb0_TEST FAIL\n"); return 1; }
    PProgressDisplay.Data = 0;
    if (IsActive() || display.Total() != 2) { printf("009e9fb0_TEST FAIL\n"); return 1; }
    printf("009e9fb0_TEST PASS\n");
    return 0;
}
