// Test for CScriptDefinitionManager::InitAndCompile() -- builds the five symbol paths and two compile paths in retail order, hands them to
// the manager, compiles, clears the symbols, saves the string table only when binary definitions are saved, then sets the global script def.
// ---- the whole function on the row's own object ------------------------------------------------------------------------------------------
// The object brings vector<CWideString>::operator= 0x00433DF0 and _M_insert_overflow 0x00412330 of its own. The test hands over path lists that
// are empty, equally long, longer and shorter with free room, and looks at the lists, at every string that is made and given up, and at the steps.
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
// The memory of the lists: the object asks here, and every string must lie in a block that is in use or on the stack.
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap(void);
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, unsigned long size);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);
#pragma comment(lib, "kernel32.lib")
struct PBlock { char* Start; size_t Size; bool Used; };
static PBlock g_p_blocks[32]; static int g_p_block_count; static bool g_p_watch, g_p_bad; static char* g_p_stack;
static void* PGet(size_t size) { return HeapAlloc(GetProcessHeap(), 0, size ? size : 1); }
static void PGive(void* p) { HeapFree(GetProcessHeap(), 0, p); }
extern "C" void* __cdecl malloc(size_t size)
{
    char* p = (char*)PGet(size);
    if (g_p_watch) { if (g_p_block_count == 32) { printf("too many blocks\n"); exit(2); } PBlock& b = g_p_blocks[g_p_block_count++]; b.Start = p; b.Size = size; b.Used = true; }
    return p;
}
extern "C" void __cdecl free(void* p)
{
    if (!g_p_watch) { if (p) PGive(p); return; }
    for (int i = 0; i < g_p_block_count; ++i) if (g_p_blocks[i].Used && g_p_blocks[i].Start == p) { g_p_blocks[i].Used = false; return; }   // no address comes back
    if (p) { printf("a block is given back that is none\n"); g_p_bad = true; }
}
static bool PPlace(const void* self)
{
    const char* p = (const char*)self; char here;
    if (p > &here && p < g_p_stack) return true;
    for (int i = 0; i < g_p_block_count; ++i) if (g_p_blocks[i].Used && p >= g_p_blocks[i].Start && p + 4 <= g_p_blocks[i].Start + g_p_blocks[i].Size) return true;
    return false;
}
struct PText { unsigned short* Text; };
struct PList { PText* Start; PText* Finish; PText* End; };
static PText* g_p_live[256]; static int g_p_live_count;         // the places that hold a string now
static int PFind(const PText* p) { for (int i = 0; i < g_p_live_count; ++i) if (g_p_live[i] == p) return i; return -1; }
static PText* PMake(PText* self, const unsigned short* a, const unsigned short* b)
{
    if (PFind(self) >= 0 || g_p_live_count == 256 || !PPlace(self)) { printf("a string is made where one stands or where no room is\n"); g_p_bad = true; return self; }
    self->Text = (unsigned short*)PGet(2 * (wcslen(a) + wcslen(b) + 1)); wcscpy(self->Text, a); wcscat(self->Text, b);
    g_p_live[g_p_live_count++] = self;
    return self;
}
extern "C" PText* __fastcall PNewText(PText* self, int, const unsigned short* text) { return PMake(self, text, L""); }
extern "C" PText* __fastcall PNewCopy(PText* self, int, const PText* other) { if (PFind(other) < 0) g_p_bad = true; return PMake(self, other->Text, L""); }
extern "C" void __fastcall PGone(PText* self)
{
    int i = PFind(self);
    if (i < 0) { printf("a string is given up that is none\n"); g_p_bad = true; return; }
    PGive(self->Text); self->Text = 0; g_p_live[i] = g_p_live[--g_p_live_count];
}
extern "C" const PText* __fastcall PAssign(PText* self, int, const PText* other)
{
    if (PFind(self) < 0 || PFind(other) < 0) { printf("a string is assigned to none\n"); g_p_bad = true; return self; }
    if (self != other) { PGive(self->Text); self->Text = (unsigned short*)PGet(2 * (wcslen(other->Text) + 1)); wcscpy(self->Text, other->Text); }
    return self;
}
extern "C" PText* __fastcall PSum(PText* result, const PText* a, const PText* b) { return PMake(result, a->Text, b->Text); }
extern "C" PText* __fastcall PSumText(PText* result, const PText* a, const unsigned short* b) { return PMake(result, a->Text, b); }
extern "C" PText* __fastcall PHeaderDir(PText* result) { return PMake(result, L"Bank\\", L""); }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@PNewText@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@PNewCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@PGone@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@PAssign@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@PSum@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@PSumText@12")
#pragma comment(linker, "/alternatename:?GetHeaderDir@NBankFileManager@@YI?AVCWideString@@XZ=@PHeaderDir@4")
static unsigned char g_p_manager[0x100]; static char g_p_steps[16];
#define P_SYMBOLS ((PList*)(g_p_manager + 0x40))
#define P_COMPILE ((PList*)(g_p_manager + 0x4c))
static const unsigned short* const g_p_symbols[5] = { L"Bank\\*.h", L"Bank\\pc\\*.h", L"Data\\Defs\\ScriptDefs\\*.h", L"Data\\Defs\\thing_def.h", L"Data\\Defs\\ScriptDefs\\*.def" };
static const unsigned short* const g_p_compile[2] = { L"Data\\Defs\\ScriptDefs\\*.tpl", L"Data\\Defs\\ScriptDefs\\*.def" };
static bool PListIs(const PList* list, const unsigned short* const* wanted, int number)
{
    if (!list->Start || list->Finish - list->Start != number || list->End < list->Finish) { printf("the list has %d paths, wanted %d; start %p\n", (int)(list->Finish - list->Start), number, (void*)list->Start); return false; }
    for (int i = 0; i < number; ++i)
        if (PFind(list->Start + i) < 0 || wcscmp(list->Start[i].Text, wanted[i])) { printf("path %d is wrong\n", i); return false; }
    return true;
}
static void PStep(char step, bool right) { size_t n = strlen(g_p_steps); if (n < 15) { g_p_steps[n] = right ? step : '?'; g_p_steps[n + 1] = 0; } }
extern "C" void __fastcall PCompile(void* self) { PStep('C', self == g_p_manager && PListIs(P_SYMBOLS, g_p_symbols, 5) && PListIs(P_COMPILE, g_p_compile, 2)); }
extern "C" void __fastcall PClear(void* self) { PStep('X', self == g_p_manager); }
extern "C" { int g_p_table; bool g_p_save; }
extern "C" void __fastcall PSave(void* self, int, bool lock) { PStep('S', self == &g_p_table && lock == true); }
extern "C" void __fastcall PSetGlobal() { PStep('G', true); }
#pragma comment(linker, "/alternatename:?Compile@CDefinitionManager@@QAEXXZ=@PCompile@4")
#pragma comment(linker, "/alternatename:?ClearSymbols@CDefinitionManager@@QAEXXZ=@PClear@4")
#pragma comment(linker, "/alternatename:?SaveTable@CDefStringTable@@QAEX_N@Z=@PSave@12")
#pragma comment(linker, "/alternatename:?SetGlobalScriptDef@@YIXXZ=@PSetGlobal@0")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_p_table")
#pragma comment(linker, "/alternatename:?g_bSaveBinaryDefinitions@@3_NA=_g_p_save")
extern "C" void __fastcall InitAndCompileOfRow(void* self);
#pragma comment(linker, "/alternatename:@InitAndCompileOfRow@4=?InitAndCompile@CScriptDefinitionManager@@UAEXXZ")
static void PFill(PList* list, int size, int room)
{
    list->Start = room ? (PText*)malloc(room * sizeof(PText)) : 0; list->Finish = list->Start + size; list->End = list->Start + room;
    for (int i = 0; i < size; ++i) PMake(list->Start + i, L"old", L"");
}
static bool RowIsRight()
{
    int top; g_p_stack = (char*)&top;
    for (int room = 0; room <= 9; ++room) for (int size = 0; size <= room; ++size) {
        memset(g_p_manager, 0xA5, sizeof g_p_manager); g_p_steps[0] = 0; g_p_live_count = 0; g_p_bad = false; g_p_save = (size & 1) != 0;
        g_p_block_count = 0; g_p_watch = true;
        PFill(P_SYMBOLS, size, room); PFill(P_COMPILE, size, room);
        PText *symbols = P_SYMBOLS->Start, *compile = P_COMPILE->Start;
        int first = g_p_block_count, n = 0;
        InitAndCompileOfRow(g_p_manager);
        g_p_watch = false;
        unsigned int sizes[8] = { 4, 8, 16, 32, 4, 8 }; n = 6;          // the two local lists grow to 1, 2, 4, 8 and to 1, 2 strings
        if (room < 5) sizes[n++] = 20;
        if (room < 2) sizes[n++] = 8;
        bool right = g_p_block_count == first + n;
        for (int k = 0; right && k < n; ++k) right = g_p_blocks[first + k].Size == sizes[k];
        int used = 0;
        for (int b = 0; b < g_p_block_count; ++b) if (g_p_blocks[b].Used) { ++used; right = right && ((PText*)g_p_blocks[b].Start == P_SYMBOLS->Start || (PText*)g_p_blocks[b].Start == P_COMPILE->Start); }
        if (!right || used != 2) { printf("room %d, size %d: the memory of the lists is wrong, %d blocks are in use\n", room, size, used); return false; }
        if (g_p_bad || strcmp(g_p_steps, g_p_save ? "CXSG" : "CXG")) { printf("room %d, size %d: steps %s\n", room, size, g_p_steps); return false; }
        if (!PListIs(P_SYMBOLS, g_p_symbols, 5) || !PListIs(P_COMPILE, g_p_compile, 2)) return false;
        if (g_p_live_count != 7) { printf("room %d, size %d: %d strings are left, wanted 7\n", room, size, g_p_live_count); return false; }
        if (room >= 5 ? P_SYMBOLS->Start != symbols || P_SYMBOLS->End != symbols + room : P_SYMBOLS->End != P_SYMBOLS->Start + 5) { printf("the room of the symbol paths is wrong\n"); return false; }
        if (room >= 2 ? P_COMPILE->Start != compile || P_COMPILE->End != compile + room : P_COMPILE->End != P_COMPILE->Start + 2) { printf("the room of the compile paths is wrong\n"); return false; }
        for (int i = 0; i < (int)sizeof g_p_manager; ++i) if ((i < 0x40 || i >= 0x58) && g_p_manager[i] != 0xA5) { printf("byte %x of the manager changed\n", i); return false; }
        for (int b2 = 0; b2 < g_p_block_count; ++b2) PGive(g_p_blocks[b2].Start);
    }
    return true;
}
// ---- the model of the function, as before --------------------------------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
static char g_log[256];
static bool g_bSaveBinaryDefinitions = true;
struct PathList { int n; char p[8][48]; PathList() : n(0) { } void push_back(const char* a, const char* b) { std::strcpy(p[n], a); std::strcat(p[n], b); ++n; } };
class CScriptDefinitionManager { public:
    PathList SymbolPathList, CompilePathList;
    void Compile() { std::strcat(g_log, "C"); }
    void ClearSymbols() { std::strcat(g_log, "X"); }
    void InitAndCompile();
};
static void SaveTable() { std::strcat(g_log, "S"); }
static void SetGlobalScriptDef() { std::strcat(g_log, "G"); }
void CScriptDefinitionManager::InitAndCompile()
{
    PathList symbolPaths, compilePaths;
    const char* header = "Data\\Symbols\\";
    char headerPc[64]; std::strcpy(headerPc, header); std::strcat(headerPc, "pc\\");
    symbolPaths.push_back(header, "*.h");
    symbolPaths.push_back(headerPc, "*.h");
    symbolPaths.push_back("Data\\Defs\\", "ScriptDefs\\*.h");
    symbolPaths.push_back("Data\\Defs\\", "thing_def.h");
    symbolPaths.push_back("Data\\Defs\\", "ScriptDefs\\*.def");
    compilePaths.push_back("Data\\Defs\\", "ScriptDefs\\*.tpl");
    compilePaths.push_back("Data\\Defs\\", "ScriptDefs\\*.def");
    SymbolPathList = symbolPaths;
    CompilePathList = compilePaths;
    Compile();
    ClearSymbols();
    if (g_bSaveBinaryDefinitions)
        SaveTable();
    SetGlobalScriptDef();
}
int main()
{
    if (!RowIsRight()) { std::printf("00cd3f50_TEST FAIL\n"); return 1; }
    CScriptDefinitionManager m;
    m.InitAndCompile();
    bool ok = std::strcmp(g_log, "CXSG") == 0 && m.SymbolPathList.n == 5 && m.CompilePathList.n == 2
        && std::strcmp(m.SymbolPathList.p[1], "Data\\Symbols\\pc\\*.h") == 0 && std::strcmp(m.CompilePathList.p[0], "Data\\Defs\\ScriptDefs\\*.tpl") == 0;
    g_log[0] = 0; g_bSaveBinaryDefinitions = false;
    m.InitAndCompile();
    ok = ok && std::strcmp(g_log, "CXG") == 0;
    if (!ok) { std::printf("00cd3f50_TEST FAIL\n"); return 1; }
    std::printf("00cd3f50_TEST PASS\n");
    return 0;
}