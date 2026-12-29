// Behaviour test for 0x00CB2820 DrawCaret(x, y, height) of ImeUi.cpp, linked with the row object.
#include <cstdio>
struct IMEUI_APPEARANCE { unsigned long color[3]; unsigned char symbol[3]; void* symbolFont; unsigned long cand[3], comp[5]; unsigned char compTranslucence;
    unsigned long compColorText; unsigned char caretWidth, caretYMargin; };
struct CompStringAttribute { unsigned int caretX, caretY; void* pFont; unsigned long colorComp, colorCand; long margins[4]; };
bool g_bCaretDraw; IMEUI_APPEARANCE gSkinIME; CompStringAttribute g_CaretInfo;
static int g_n = 0, g_r[4]; static unsigned long g_color = 0;
static void __fastcall Rect(int x1, int y1, int x2, int y2, unsigned long color) { ++g_n; g_r[0] = x1; g_r[1] = y1; g_r[2] = x2; g_r[3] = y2; g_color = color; }
extern void (__fastcall* ImeUiCallback_DrawRect)(int, int, int, int, unsigned long);
void (__fastcall* ImeUiCallback_DrawRect)(int, int, int, int, unsigned long) = Rect;
void __fastcall ImeUi_DrawCaret_caller(unsigned long x, unsigned long y, unsigned long height);

int main()
{
    gSkinIME.caretWidth = 2; gSkinIME.caretYMargin = 3; g_CaretInfo.colorComp = 0xff102030; g_CaretInfo.colorCand = 5;
    ImeUi_DrawCaret_caller(10, 20, 30);
    bool ok = g_n == 0;                                                       // the blink is off
    g_bCaretDraw = true; ImeUi_DrawCaret_caller(10, 20, 30);
    ok &= g_n == 1 && g_r[0] == 10 && g_r[1] == 23 && g_r[2] == 12 && g_r[3] == 47 && g_color == 0xff102030;
    std::printf(ok ? "00cb2820_TEST PASS\n" : "00cb2820_TEST FAIL\n");
    return ok ? 0 : 1;
}
