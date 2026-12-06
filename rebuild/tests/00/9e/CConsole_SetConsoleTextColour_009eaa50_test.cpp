// Test for 0x009EAA50 CConsole::SetConsoleTextColour: the TextColour takes R, G, B from the first three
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
    static void SetConsoleTextColour(CConsole& console, const CGenericVar* args)
    { console.TextColour.SetChannels(args[0].ValULONG, args[1].ValULONG, args[2].ValULONG, 255); }
    CRGBColour HistoryWindowColour, ClientWindowColour, HelpWindowColour, ScrollBarColour, TextColour;
};
int main()
{
    CConsole c; c.TextColour.R = c.TextColour.G = c.TextColour.B = c.TextColour.A = 0;
    c.ClientWindowColour.R = 9;
    CGenericVar args[3]; args[0].ValULONG = 10; args[1].ValULONG = 0x120; args[2].ValULONG = 30;
    CConsole::SetConsoleTextColour(c, args);
    bool ok = c.TextColour.R == 10 && c.TextColour.G == 0x20 && c.TextColour.B == 30 &&
              c.TextColour.A == 255 && c.ClientWindowColour.R == 9;
    puts(ok ? "009eaa50_TEST PASS" : "009eaa50_TEST FAIL");
    return ok ? 0 : 1;
}