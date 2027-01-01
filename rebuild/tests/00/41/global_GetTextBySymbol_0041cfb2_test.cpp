// Behaviour test for 0x0041CFB2 GetTextBySymbol: includes the source of the row. The text bank of the game comes first, then that of the frontend; an empty text counts as not found; without any the symbol itself is the text. Only the result stays alive.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "0041cfb2.cpp"
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??9CWideString@@QBE_NABV0@@Z=@Differs@12")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@J@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateFromCharString@CWideString@@SI?AV1@ABVCCharString@@@Z=@Create@8")
#pragma comment(linker, "/alternatename:?Get@CGameJoystickManager@@SIAAV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetMainPlayerJoystickDeviceNumber@CGameJoystickManager@@QBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@Find@16")
#pragma comment(linker, "/alternatename:?NullString@CWideString@@2V1@A=_g_null")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_main")
#pragma comment(linker, "/alternatename:?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A=_g_front")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
extern "C" { const char* g_null = "null"; void* g_main; void* g_front; }
static char g_mainData[0x40], g_frontData[0x80]; static long g_mainBank, g_frontBank; static const char* g_symbol = "symbol"; static const char *g_mainText, *g_frontText; static int g_live, g_askedMain, g_askedFront, g_made;
extern "C" void* __fastcall Create(const char** out, const void* symbol) { WANT(symbol == &g_symbol); *out = "made"; ++g_live; ++g_made; return out; }
extern "C" void* __fastcall Copy(const char** self, int, const char* const* other) { WANT(strcmp(*other, "gone") != 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_live; }
extern "C" bool __fastcall Differs(const char* const* self, int, const char* const* other) { WANT(other == &g_null); return strcmp(*self, *other) != 0; }
extern "C" void* __fastcall Find(const void* bank, int, const char** out, const void* symbol)
{
    WANT(symbol == &g_symbol && (bank == &g_mainBank || bank == &g_frontBank)); bool main = bank == &g_mainBank; ++(main ? g_askedMain : g_askedFront); *out = main ? g_mainText : g_frontText; ++g_live; return out;
}
int main()
{
    typedef void* (__stdcall *Function)(const char** out, const void* symbol); Function row = (Function)GetTextBySymbol;
    At<void*>(g_mainData, 0x14) = &g_mainBank; At<void*>(g_frontData, 0x60) = &g_frontBank;
    for (int i = 0; i < 16; ++i) {
        bool main = (i & 1) != 0, front = (i & 2) != 0, mainHas = (i & 4) != 0, frontHas = (i & 8) != 0; g_main = main ? g_mainData : 0; g_front = front ? g_frontData : 0; g_mainText = mainHas ? "main text" : "null"; g_frontText = frontHas ? "front text" : "null";
        g_live = g_askedMain = g_askedFront = g_made = 0; const char* out = "unset"; const char* want = main && mainHas ? "main text" : front && frontHas ? "front text" : "made"; bool first = main && mainHas;
        WANT(row(&out, &g_symbol) == &out); WANT(strcmp(out, want) == 0); WANT(g_live == 1); WANT(g_askedMain == main && g_askedFront == (front && !first) && g_made == (strcmp(want, "made") == 0));
    }
    printf(g_bad ? "0041cfb2_TEST FAIL\n" : "0041cfb2_TEST PASS\n");
    return g_bad ? 1 : 0;
}
