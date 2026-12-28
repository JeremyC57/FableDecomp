// Behaviour test for 0x009EB220, CConsole::GetRegisteredConsoleInput(name). It links the row's object.
// The name is looked up in small letters in the map of inputs; a name that is not there gives null. The small-letter string is destroyed once, after the search.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@GetInput@12=?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=@LowerCase@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetString@CParsedItem@@QBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Node { long Colour; Node *Parent, *Left, *Right; Data* Key; void* Object; void* Count; };
struct Console { unsigned char Before[0x40]; Node* Header; unsigned long Size; unsigned char Rest[0x54]; };
extern "C" void* __fastcall GetInput(Console* console, int, Data** name);

static Data** g_argument;
static int g_live, g_lowered, g_bad;
static char g_text[32];
static Data g_lower = { g_text, 0 };
extern "C" Data** __fastcall LowerCase(Data** string, int, Data** result)
{
    if (string != g_argument) g_bad = 1;
    int i = 0;
    for (const char* p = (*string)->Chars; *p; ++p) g_text[i++] = *p >= 'A' && *p <= 'Z' ? *p + 32 : *p;
    g_text[i] = 0; g_lower.Length = i; *result = &g_lower; ++g_live; ++g_lowered;
    return result;
}
extern "C" void __fastcall StringDestructor(Data** string) { if (*string != &g_lower) g_bad = 1; --g_live; }

// The search of the map, 0x009EED20: a member template, so the stand-in is a specialisation. It gives the node of the name or the header, and notes the calls.
static Console* g_console;
static int g_searches;
static Node* Search(const void* map, const void* key)
{
    if (map != &g_console->Header || *(Data* const*)key != &g_lower || g_live != 1) g_bad = 1;
    ++g_searches;
    for (Node* n = g_console->Header->Parent; n;) {
        int order = std::strcmp(g_lower.Chars, n->Key->Chars);
        if (order == 0) return n;
        n = order < 0 ? n->Left : n->Right;
    }
    return g_console->Header;
}
class CCharString; class CConsoleInputBase; template<class T> class CCountedPointer;
namespace std {
template<class A, class B> struct pair; template<class T> struct less; template<class T> struct _Select1st; template<class T> class allocator; template<class V> struct _Rb_tree_node;
template<class K, class V, class S, class C, class A> class _Rb_tree { template<class Key> _Rb_tree_node<V>* _M_find(const Key& key) const; };
typedef pair<const CCharString, CCountedPointer<CConsoleInputBase> > Input;
template<> template<> _Rb_tree_node<Input>* _Rb_tree<CCharString, Input, _Select1st<Input>, less<CCharString>, allocator<Input> >::_M_find(const CCharString& key) const { return (_Rb_tree_node<Input>*)Search(this, &key); }
}

static bool Run(int n, const char* text, int wanted)   // wanted: the number of the input, -1 = null
{
    // a balanced tree over the first n names
    static const char* names[7] = { "addgold", "god", "herogold", "listall", "noclip", "quit", "zoom" };
    static const int parent[7] = { 1, 3, 1, -1, 5, 3, 5 };
    Data keys[7]; int inputs[7]; Node nodes[7], header; Data name = { text, 0 }; Data* argument = &name; Console c, same;
    std::memset(&header, 0, sizeof header); std::memset(nodes, 0, sizeof nodes); std::memset(&c, 0xCD, sizeof c);
    header.Left = header.Right = &header;
    for (int i = 0; i < n; ++i) { keys[i].Chars = names[i]; keys[i].Length = 1; nodes[i].Key = &keys[i]; nodes[i].Object = &inputs[i]; }
    if (n == 7) {
        for (int i = 0; i < 7; ++i) { Node* p = parent[i] < 0 ? &header : &nodes[parent[i]]; nodes[i].Parent = p; if (p == &header) continue; if (i < parent[i]) p->Left = &nodes[i]; else p->Right = &nodes[i]; }
        header.Parent = &nodes[3]; header.Left = &nodes[0]; header.Right = &nodes[6];
    } else if (n == 1) { nodes[0].Parent = &header; header.Parent = header.Left = header.Right = &nodes[0]; }
    c.Header = &header; c.Size = n; same = c; g_argument = &argument; g_console = &c; g_live = g_lowered = g_bad = g_searches = 0;
    void* found = GetInput(&c, 0, &argument);
    return !g_bad && g_live == 0 && g_lowered == 1 && g_searches == 1 && !std::memcmp(&c, &same, sizeof c) && found == (wanted < 0 ? 0 : &inputs[wanted]);
}

int main()
{
    bool ok = Run(0, "god", -1) && Run(1, "AddGold", 0) && Run(1, "god", -1) && Run(7, "god", 1) && Run(7, "GOD", 1) && Run(7, "HeroGold", 2) && Run(7, "listall", 3) && Run(7, "NoClip", 4)
           && Run(7, "QUIT", 5) && Run(7, "Zoom", 6) && Run(7, "", -1) && Run(7, "gol", -1) && Run(7, "zz", -1);
    std::printf(ok ? "009eb220_TEST PASS\n" : "009eb220_TEST FAIL\n");
    return ok ? 0 : 1;
}
