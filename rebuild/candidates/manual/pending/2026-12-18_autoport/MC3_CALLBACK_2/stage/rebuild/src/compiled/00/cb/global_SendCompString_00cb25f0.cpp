// SendCompString() -- DXUT ImeUi.cpp: hand the finished composition string to the application, one character at a time, through the OnChar hook
//   when one is installed, else as WM_CHAR messages to the current window (SendKeyMsg, which flags bIsSendingKeyMessage around the send)
// Flags: /O2 /Oy /W3 /Gr /GS
// Leaf: ?SendCompString@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB25F0, 115 bytes, `__fastcall` (ImeUi.cpp is a /Gr TU), `ret`. Callees: lstrlenW (IAT 0x0143FE48),
//   ImeUiCallback_OnChar (0x0143E630, `__fastcall`, the character in cx), _SendMessage (0x0143E8C4); data g_szCompositionString 0x0143CF10,
//   g_hwndCurr 0x0143CF0C, bIsSendingKeyMessage 0x0143E8AD.
// New manifest row (missing-code inventory, kit MC3_CALLBACK_2): no manifest line held it; the landed ImeUi_Initialize 0x00CB5180 stores it in the
//   _SendCompString hook (Unicode window). Name: the ImeUi.cpp function (DirectX SDK DXUT source); Ego_r.pdb 0x00C937F0 and FableWin.pdb
//   0x0357F9E0 name it (an undecorated file-static there), here in the external spelling the landed caller binds. Shape: the SDK body with SendKeyMsg as the landed 0x00CB2710 spells it.
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const unsigned short* string);    // IAT 0x0143FE48
struct HWND__ { int unused; };   typedef HWND__* HWND;

extern long (__stdcall* _SendMessage)(HWND hwnd, unsigned int msg, unsigned int wp, long lp);   // 0x0143E8C4
extern bool bIsSendingKeyMessage;                   // 0x0143E8AD
extern HWND g_hwndCurr;                             // 0x0143CF0C
extern unsigned short g_szCompositionString[256];   // 0x0143CF10
extern void (__fastcall* ImeUiCallback_OnChar)(unsigned short wc);   // 0x0143E630

inline long SendKeyMsg(HWND hwnd, unsigned int msg, unsigned int wp)
{
    bIsSendingKeyMessage = true;
    long lRc = _SendMessage(hwnd, msg, wp, 0);
    bIsSendingKeyMessage = false;
    return lRc;
}

void __fastcall SendCompString()
{
    int i, iLen = lstrlenW(g_szCompositionString);
    if (ImeUiCallback_OnChar)
    {
        const unsigned short* pwz = g_szCompositionString;
        for (i = 0; i < iLen; i++)
        {
            ImeUiCallback_OnChar(pwz[i]);
        }
        return;
    }
    for (i = 0; i < iLen; i++)
    {
        SendKeyMsg(g_hwndCurr, 0x0102 /* WM_CHAR */, (unsigned int)g_szCompositionString[i]);
    }
}
