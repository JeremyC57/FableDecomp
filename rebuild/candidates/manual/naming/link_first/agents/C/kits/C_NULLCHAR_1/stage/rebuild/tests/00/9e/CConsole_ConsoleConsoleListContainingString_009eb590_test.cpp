// Behaviour test for 0x009EB590, CConsole::ConsoleConsoleListContainingString(console, params). It links the row's object.
// Every registered input whose name holds the first parameter, small and capital letters alike, is written to the user, in the order of the map.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ListContaining@8=?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=@LowerCase@12")
#pragma comment(linker, "/alternatename:?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z=@SendToUser@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Input { void* Table; Data* Name; };
struct Node { long Colour; Node *Parent, *Left, *Right; Data* Key; Input* Object; void* Count; };
struct Var { void* Table; long Type; Data* String; long Rest[4]; };
struct Vars { Var *First, *Last, *End; };
struct Console { unsigned char Before[0x40]; Node* Header; unsigned long Size; };
extern "C" void __fastcall ListContaining(Console* console, const Vars* params);

static Console g_console;
static int g_live, g_bad, g_sent, g_lowered;
static Data** g_messages[8];
static Data g_lower[16];
static char g_text[16][16];
extern "C" const char g_nullChar = 0;
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { ++g_live; *to = *from; return to; }
extern "C" void __fastcall StringDestructor(Data**) { --g_live; }
extern "C" Data** __fastcall LowerCase(Data** string, int, Data** result)
{
    ++g_live; *result = 0;
    if (!*string) return result;
    int n = g_lowered++ & 15, i = 0;
    for (const char* p = (*string)->Chars; *p; ++p) g_text[n][i++] = *p >= 'A' && *p <= 'Z' ? *p + 32 : *p;
    g_text[n][i] = 0; g_lower[n].Chars = g_text[n]; g_lower[n].Length = i; *result = &g_lower[n];
    return result;
}
extern "C" void __fastcall SendToUser(Console* console, int, Data** message) { if (console != &g_console || g_sent > 7 || g_live != 0) { g_bad = 1; return; } g_messages[g_sent++] = message; }

static bool Run(int n, const char* text, const char* wanted)
{
    // a balanced tree over the first n names; wanted holds the numbers of the names that must come, in order
    static const char* names[7] = { "AddGold", "god", "HeroGold", "ListAll", "NoClip", "Quit", 0 };
    static const int parent[7] = { 1, 3, 1, -1, 5, 3, 5 };
    Data data[7]; Input inputs[7]; Node nodes[7], header; Data what = { text, (long)(text ? std::strlen(text) : 0) }; Var vars[2]; Vars params = { vars, vars + 2, vars + 2 };
    std::memset(&header, 0, sizeof header); std::memset(nodes, 0, sizeof nodes); std::memset(vars, 0, sizeof vars);
    vars[0].String = text ? &what : 0; Data other = { "zzz", 3 }; vars[1].String = &other;
    header.Left = header.Right = &header;
    for (int i = 0; i < n; ++i) { data[i].Chars = names[i]; data[i].Length = 1; inputs[i].Table = 0; inputs[i].Name = names[i] ? &data[i] : 0; nodes[i].Object = &inputs[i]; }
    if (n == 7) {
        for (int i = 0; i < 7; ++i) { Node* p = parent[i] < 0 ? &header : &nodes[parent[i]]; nodes[i].Parent = p; if (p == &header) continue; if (i < parent[i]) p->Left = &nodes[i]; else p->Right = &nodes[i]; }
        header.Parent = &nodes[3]; header.Left = &nodes[0]; header.Right = &nodes[6];
    } else if (n == 1) { nodes[0].Parent = &header; header.Parent = header.Left = header.Right = &nodes[0]; }
    g_console.Header = &header; g_console.Size = n; g_sent = 0;
    ListContaining(&g_console, &params);
    if (g_bad || g_live != 0 || g_sent != (int)std::strlen(wanted)) return false;
    for (int i = 0; i < g_sent; ++i) if (g_messages[i] != &inputs[wanted[i] - '0'].Name) return false;
    return true;
}

int main()
{
    bool ok = Run(0, "a", "") && Run(1, "GOLD", "0") && Run(1, "x", "") && Run(7, "gold", "02") && Run(7, "GO", "012") && Run(7, "l", "0234") && Run(7, "quit", "5") && Run(7, "zzz", "")
           && Run(7, "", "0123456") && Run(7, 0, "0123456");
    std::printf(ok ? "009eb590_TEST PASS\n" : "009eb590_TEST FAIL\n");
    return ok ? 0 : 1;
}
