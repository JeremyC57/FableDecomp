// Test for 0x009EAAB0 CConsole::SetConsoleClientWindowColour: the ClientWindowColour takes R, G, B from the first three
// console arguments (narrowed to bytes) and alpha 255; the other colours are untouched.
#include <stdio.h>
class CGenericVar { public: unsigned int ValULONG; };
class CRGBColour {
public:
    unsigned char B, G, R, A;
    void SetChannels(int r, int g, int b, int a) { R = (unsigned char)r; G = (unsigned char)g; B = (unsigned char)b; A = (unsigned char)a; }
};
class CConsole {
public:
    static void SetConsoleClientWindowColour(CConsole& console, const CGenericVar* args)
    { console.ClientWindowColour.SetChannels(args[0].ValULONG, args[1].ValULONG, args[2].ValULONG, 255); }
    CRGBColour HistoryWindowColour, ClientWindowColour, HelpWindowColour, ScrollBarColour, TextColour;
};
int main()
{
    CConsole c; c.ClientWindowColour.R = c.ClientWindowColour.G = c.ClientWindowColour.B = c.ClientWindowColour.A = 0;
    c.HelpWindowColour.R = 9;
    CGenericVar args[3]; args[0].ValULONG = 10; args[1].ValULONG = 0x120; args[2].ValULONG = 30;
    CConsole::SetConsoleClientWindowColour(c, args);
    bool ok = c.ClientWindowColour.R == 10 && c.ClientWindowColour.G == 0x20 && c.ClientWindowColour.B == 30 &&
              c.ClientWindowColour.A == 255 && c.HelpWindowColour.R == 9;
    puts(ok ? "009eaab0_TEST PASS" : "009eaab0_TEST FAIL");
    return ok ? 0 : 1;
}