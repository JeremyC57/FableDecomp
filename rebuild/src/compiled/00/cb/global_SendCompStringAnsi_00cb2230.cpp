// SendCompString_Ansi() -- DXUT ImeUi.cpp's SendCompString for an ANSI window: the OnChar hook gets the wide composition string character by
//   character when one is installed; otherwise the string is converted to the input code page and each byte is sent as WM_CHAR (SendKeyMsg)
// Leaf: ?SendCompString_Ansi@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2230, 209 bytes, `__fastcall` (ImeUi.cpp, /Gr /GS: security cookie 0x0139C8A8, __security_check_cookie
//   0x00BFE9F9), `ret`. Callees: ImeUiCallback_OnChar (0x0143E630), WideCharToMultiByte (IAT 0x0143FD98) with g_uCodePage (0x0143E8BC), _SendMessage
//   (0x0143E8C4); data g_szCompositionString 0x0143CF10, g_hwndCurr 0x0143CF0C, bIsSendingKeyMessage 0x0143E8AD; a 512-byte frame buffer.
// New manifest row (missing-code inventory, kit MC3_CALLBACK_2): no manifest line held it; the landed ImeUi_Initialize 0x00CB5180 stores it in the
//   _SendCompString hook for an ANSI window. Name: the landed caller's descriptive spelling (the Unicode twin is SendCompString 0x00CB25F0);
//   no PDB names it. Shape: the SDK body's non-UNICODE branch, SendKeyMsg as the landed 0x00CB2710 spells it.
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int codePage, unsigned long flags, const unsigned short* wide, int wideCount,
                                                                   char* multi, int multiCount, const char* defaultChar, int* usedDefault);   // IAT 0x0143FD98
struct HWND__ { int unused; };   typedef HWND__* HWND;

extern long (__stdcall* _SendMessage)(HWND hwnd, unsigned int msg, unsigned int wp, long lp);   // 0x0143E8C4
extern bool bIsSendingKeyMessage;                   // 0x0143E8AD
extern HWND g_hwndCurr;                             // 0x0143CF0C
extern unsigned short g_szCompositionString[256];   // 0x0143CF10
extern unsigned int g_uCodePage;                    // 0x0143E8BC
extern void (__fastcall* ImeUiCallback_OnChar)(unsigned short wc);   // 0x0143E630

inline long SendKeyMsg(HWND hwnd, unsigned int msg, unsigned int wp)
{
    bIsSendingKeyMessage = true;
    long lRc = _SendMessage(hwnd, msg, wp, 0);
    bIsSendingKeyMessage = false;
    return lRc;
}

void __fastcall SendCompString_Ansi()
{
    char szCompStr[512];
    if (ImeUiCallback_OnChar)
    {
        for (int i = 0; g_szCompositionString[i]; i++)
            ImeUiCallback_OnChar(g_szCompositionString[i]);
        return;
    }
    int iLen = WideCharToMultiByte(g_uCodePage, 0, g_szCompositionString, -1, szCompStr, sizeof(szCompStr), 0, 0) - 1;
    for (int i = 0; i < iLen; i++)
    {
        SendKeyMsg(g_hwndCurr, 0x0102 /* WM_CHAR */, (unsigned char)szCompStr[i]);
    }
}
