#include <stdio.h>

class CProgressDisplay
{
public:
    virtual bool IsActive() const;
    unsigned char unknown04[0x75];
    unsigned char active79;
};

int main()
{
    CProgressDisplay display;
    display.active79 = 0;
    if (display.IsActive())
        return 1;

    display.active79 = 1;
    if (!display.IsActive())
        return 2;

    display.active79 = 0x80;
    if (!display.IsActive())
        return 3;

    printf("FABLETLC_PROGRESS_DISPLAY_IS_ACTIVE_BEHAVIOR PASS\n");
    return 0;
}
