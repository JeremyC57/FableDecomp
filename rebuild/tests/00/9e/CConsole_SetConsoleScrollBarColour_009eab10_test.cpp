// Test for 0x009EAB10 CConsole::SetConsoleScrollBarColour: the ScrollBarColour takes R, G, B from the first three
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
    static void SetConsoleScrollBarColour(CConsole& console, const CGenericVar* args)
    { console.ScrollBarColour.SetChannels(args[0].ValULONG, args[1].ValULONG, args[2].ValULONG, 255); }
    CRGBColour HistoryWindowColour, ClientWindowColour, HelpWindowColour, ScrollBarColour, TextColour;
};
int main()
{
    CConsole c; c.ScrollBarColour.R = c.ScrollBarColour.G = c.ScrollBarColour.B = c.ScrollBarColour.A = 0;
    c.ClientWindowColour.R = 9;
    CGenericVar args[3]; args[0].ValULONG = 10; args[1].ValULONG = 0x120; args[2].ValULONG = 30;
    CConsole::SetConsoleScrollBarColour(c, args);
    bool ok = c.ScrollBarColour.R == 10 && c.ScrollBarColour.G == 0x20 && c.ScrollBarColour.B == 30 &&
              c.ScrollBarColour.A == 255 && c.ClientWindowColour.R == 9;
    puts(ok ? "009eab10_TEST PASS" : "009eab10_TEST FAIL");
    return ok ? 0 : 1;
}