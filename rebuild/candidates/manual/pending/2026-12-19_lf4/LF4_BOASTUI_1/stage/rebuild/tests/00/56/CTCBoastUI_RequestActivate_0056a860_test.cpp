// Behaviour test for 0x0056A860 CTCBoastUI::RequestActivate: a request is recorded only when none is pending, the UI is not
// active and it is not quitting (host model of the three flags at their retail offsets).
#include <stdio.h>

class CTCBoastUI { public:
    char pad0[0x18];
    bool Active;                  // +0x18
    char pad19[0x0f];
    bool Quitting;                // +0x28
    bool AllowedToOpen;           // +0x29
    bool ActivationRequested;     // +0x2a
    void RequestActivate()
    {
        if (!ActivationRequested && !Active && !Quitting)
            ActivationRequested = true;
    }
};

int main()
{
    CTCBoastUI o;
    int ok = 1;

    /* Case 1: all clear -> the request is recorded */
    o.Active = false; o.Quitting = false; o.ActivationRequested = false;
    o.RequestActivate();
    if (!o.ActivationRequested) ok = 0;

    /* Case 2: already active -> no request */
    o.Active = true; o.Quitting = false; o.ActivationRequested = false;
    o.RequestActivate();
    if (o.ActivationRequested) ok = 0;

    /* Case 3: quitting -> no request */
    o.Active = false; o.Quitting = true; o.ActivationRequested = false;
    o.RequestActivate();
    if (o.ActivationRequested) ok = 0;

    /* Case 4: already requested -> stays requested */
    o.Active = false; o.Quitting = false; o.ActivationRequested = true;
    o.RequestActivate();
    if (!o.ActivationRequested) ok = 0;

    if (ok) { printf("OK_0x0056a860\n"); return 0; }
    printf("BAD_0x0056a860\n"); return 1;
}
