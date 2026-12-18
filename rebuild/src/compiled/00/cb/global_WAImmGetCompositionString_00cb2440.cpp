// WA_ImmGetCompositionString(HIMC himc, unsigned long dwIndex, void* lpBuf, unsigned long dwBufLen) -- DXUT ImeUi.cpp ANSI-IMM wrapper: fetch the composition data with ImmGetCompositionStringA into a 512-byte stack buffer and return it in Unicode terms (strings widened with MultiByteToWideChar in g_uCodePage, the cursor position halved, the attribute bytes collapsed to one per character using the lead-byte table)
// Flags: /Gr /GS
// Leaf: ?WA_ImmGetCompositionString@@YGJPAUHIMC__@@KPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2440, 323 bytes (336 with padding), __stdcall (`ret 10h`; WINAPI in a /Gr TU), /GS frame
//   (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9: the two 0x200-byte char buffers).
// Identity (two sources): Ego_r.pdb ImeUi.obj S_LPROC32 WA_ImmGetCompositionString (0x00C933C0) + FableWin.pdb (0x0357F4A0); the donor
//   order ComposeCandidateLine, WA_GetCandidateList, WA_ImmGetCompositionString matches retail (0x00CB2590 region, the landed
//   WA_GetCandidateList 0x00CB2310, then this row). The manifest's "_ImmGetCandidateListA@16" CAND label is wrong (this body calls
//   ImmGetCompositionStringA, import thunk 0x00CB5522, with GCS_COMPATTR / GCS_CURSORPOS / GCS_COMPSTR / GCS_RESULTSTR).
// Callees: imm32 ImmGetCompositionStringA (thunk 0x00CB5522), kernel32 MultiByteToWideChar (IAT 0x0143FE74).
// Globals: g_uCodePage 0x0143E8BC, LeadByteTable 0x0143CE08 (the landed 0x00CB4340 / CheckInputLocale 0x00CB37A0 spelling).
// Levers: the attribute copy is spelled `*pOut++ = pszMb[i];` (pOut's increment scheduled before the lead-byte test); the
//   `*pOut = ...; ...; pOut++;` spelling gives the same size with the increment after the branch.
struct HIMC__ { int unused; };   typedef HIMC__* HIMC;
typedef unsigned char BYTE;
#define GCS_COMPATTR   0x0010
#define GCS_CURSORPOS  0x0080
#define GCS_COMPSTR    0x0008
#define GCS_RESULTSTR  0x0800
#define _IsLeadByte(x) (LeadByteTable[(BYTE)(x)])

extern "C" long __stdcall ImmGetCompositionStringA(HIMC himc, unsigned long dwIndex, void* lpBuf,
                                                   unsigned long dwBufLen);              // import thunk 0x00CB5522
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags,
    const char* lpMultiByteStr, int cbMultiByte, unsigned short* lpWideCharStr, int cchWideChar);   // [0x0143FE74]

extern unsigned int g_uCodePage;                                                        // 0x0143E8BC
extern BYTE LeadByteTable[256];                                                         // 0x0143CE08

long __stdcall WA_ImmGetCompositionString(HIMC himc, unsigned long dwIndex, void* lpBuf, unsigned long dwBufLen)
{
    char pszMb[256 * 2];
    unsigned long dwRet = ImmGetCompositionStringA(himc, dwIndex, pszMb, sizeof(pszMb));
    switch (dwIndex) {
    case GCS_RESULTSTR:
    case GCS_COMPSTR:
        if (dwRet) {
            pszMb[dwRet] = 0;
            dwRet = (unsigned long)MultiByteToWideChar(g_uCodePage, 0, pszMb, -1, (unsigned short*)lpBuf, dwBufLen);
            if (dwRet) {
                // Note that ImmGetCompositionString() returns number of bytes and MultiByteToWideChar returns number of characters.
                dwRet = (dwRet - 1) * sizeof(unsigned short);
            }
        }
        break;
    case GCS_CURSORPOS:
        dwRet /= 2;
        break;
    case GCS_COMPATTR: {
        char pszMb2[256 * 2];
        unsigned long dwRet2 = ImmGetCompositionStringA(himc, GCS_COMPSTR, pszMb2, sizeof(pszMb2));
        if (!dwRet2) {
            dwRet2 = ImmGetCompositionStringA(himc, GCS_RESULTSTR, pszMb2, sizeof(pszMb2));
            if (!dwRet2) {
                return 0;
            }
        }
        char* pOut = (char*)lpBuf;
        for (unsigned long i = 0; i < dwRet; i++) {
            *pOut++ = pszMb[i];   // copy attribute
            if (_IsLeadByte(pszMb2[i]))
                i++;
        }
        dwRet = pOut - (char*)lpBuf;
        }
        break;
    }
    return dwRet;
}
