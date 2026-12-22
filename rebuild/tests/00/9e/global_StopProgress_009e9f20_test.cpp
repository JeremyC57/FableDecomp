// Behaviour test for NProgressDisplay::StopProgress (0x009E9F20): with a display installed slot 2 is called once with both flags and no other slot; without one nothing is called.
#include <stdio.h>
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"
namespace NProgressDisplay { CCountedPointer<CAProgressDisplay> PProgressDisplay; void __fastcall StopProgress(bool, bool); }
#ifndef FABLE_TEST_LINK_SUBJECT
#include "../src/compiled/00/9e/global_StopProgress_009e9f20.cpp"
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
    StopProgress(true, false);
    CTestDisplay display;
    PProgressDisplay.Data = &display;
    StopProgress(true, false);
    if (display.Calls[2] != 1 || display.Total() != 1 || display.First != true || display.Second != false) { printf("FAIL c1\n"); return 1; }
    StopProgress(false, true);
    if (display.Calls[2] != 2 || display.Total() != 2 || display.First != false || display.Second != true) { printf("FAIL c2\n"); return 1; }
    PProgressDisplay.Data = 0;
    StopProgress(true, true);
    if (display.Total() != 2) { printf("FAIL null\n"); return 1; }
    printf("OK_009e9f20\n");
    return 0;
}
