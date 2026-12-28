// Behaviour test for 0x009EB430, CConsole::RunCommandLine(). It links the row's object.
// A known command gets the whole line, an unknown one and a line that does not begin with a name give their messages, an empty line does nothing. Each string,
// the parser and its list are taken down once; the console itself does not change.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@RunCommandLine@4=?RunCommandLine@CConsole@@AAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringEmpty@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringFrom@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=@LowerCase@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@Concatenate@12")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z=@ParserConstructor@24")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ=@ListDestructor@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z=@ReadNextItem@12")
#pragma comment(linker, "/alternatename:?GetString@CParsedItem@@QBEABVCCharString@@XZ=@ItemString@4")
#pragma comment(linker, "/alternatename:?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z=@SendMessageToUser@12")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; char Text[64]; bool Live; };
struct Node { long Colour; Node *Parent, *Left, *Right; Data* Key; void* Object; void* Count; };
struct Console { unsigned char Before[0x20]; Data* Line; unsigned char Middle[0x1C]; Node* Header; unsigned long Size; unsigned char Rest[0x54]; };
struct Parser { const void* Table; char* String; unsigned long Offset; Data *Filename, *Temporary; void* Comments; void* Callback; long Position[3]; };
struct Item { long Type, Value; Data* String; };
struct Input { const void* const* Table; };
extern "C" void __fastcall RunCommandLine(Console* console);

static Data g_pool[64];
static Console* g_console;
static Parser* g_parser;
static const Item* g_item;
static const char* g_line;
static int g_used, g_live, g_bad, g_parsers, g_lists, g_bases, g_lowered, g_searches, g_messages, g_runs;
static char g_message[64], g_ran[64];
static Input* g_input;

static const char* Text(Data* const* string) { return *string ? (*string)->Chars : ""; }
static Data** Make(Data** string, const char* text, int length)
{
    Data* d = &g_pool[g_used++]; std::memcpy(d->Text, text, length); d->Text[length] = 0; d->Chars = d->Text; d->Length = length; d->Live = true; ++g_live;
    *string = d; return string;
}
extern "C" Data** __fastcall StringCopy(Data** string, int, Data* const* from) { return Make(string, Text(from), (int)std::strlen(Text(from))); }
extern "C" Data** __fastcall StringEmpty(Data** string) { return Make(string, "", 0); }
extern "C" Data** __fastcall StringFrom(Data** string, int, const char* text, long length) { if (length != -1) g_bad = 1; return Make(string, text, (int)std::strlen(text)); }
extern "C" void __fastcall StringDestructor(Data** string)
{
    Data* d = *string;
    if (d < g_pool || d >= g_pool + g_used || !d->Live) { g_bad = 1; return; }
    d->Live = false; std::memset(d->Text, '?', sizeof d->Text - 1); --g_live;   // a string that is used afterwards has another text
}
extern "C" Data** __fastcall LowerCase(Data* const* string, int, Data** result)
{
    Make(result, Text(string), (int)std::strlen(Text(string))); ++g_lowered;
    for (char* p = (*result)->Text; *p; ++p) if (*p >= 'A' && *p <= 'Z') *p += 32;
    return result;
}
extern "C" Data** __fastcall Concatenate(Data** result, const char* text, Data* const* string)
{
    char sum[64]; std::strcpy(sum, text); std::strcat(sum, Text(string)); return Make(result, sum, (int)std::strlen(sum));
}
extern "C" Parser* __fastcall ParserConstructor(Parser* parser, int, Data* const* text, void* callback, Data* const* filename, long offset)
{
    if (std::strcmp(Text(text), g_line) || callback || Text(filename)[0] || offset) g_bad = 1;
    ++g_parsers; g_parser = parser; parser->String = (char*)g_line; Make(&parser->Filename, "", 0); Make(&parser->Temporary, "", 0);
    return parser;
}
extern "C" void __fastcall ListDestructor(void** list) { if (list != &g_parser->Comments) g_bad = 1; ++g_lists; }
extern "C" void __fastcall BaseDestructor(void* object) { if (object != g_parser || g_lists != 1 || g_live) g_bad = 1; ++g_bases; }
extern "C" bool __fastcall ReadNextItem(Parser* parser, int, Item* item)
{
    if (parser != g_parser) g_bad = 1;
    g_item = item;
    const char* p = parser->String; while (*p == ' ') ++p;
    if (!*p) { item->Type = 0; return false; }
    int n = 0; while (p[n] && p[n] != ' ') ++n;
    bool letter = (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z');
    StringDestructor(&item->String); Make(&item->String, p, n);
    item->Type = letter ? 2 : *p >= '0' && *p <= '9' ? 3 : 1;   // a name, a number, a sign
    return true;
}
extern "C" Data* const* __fastcall ItemString(const Item* item) { if (item != g_item || item->Type != 2) g_bad = 1; return &item->String; }
extern "C" void __fastcall SendMessageToUser(Console* console, int, Data* const* message) { if (console != g_console) g_bad = 1; std::strcpy(g_message, Text(message)); ++g_messages; }
static bool __fastcall Process(Input* input, int, Data* const* line, Console* console) { if (console != g_console) g_bad = 1; g_input = input; std::strcpy(g_ran, Text(line)); ++g_runs; return false; }
static void __fastcall Wrong(Input*) { std::printf("009eb430_TEST FAIL wrong slot\n"); std::exit(3); }

// The search of the map, 0x009EED20: a member template, so the stand-in is a specialisation. The tree has at most two nodes, "god" and its right child "listall".
static Node* Search(const void* map, const void* key)
{
    if (map != &g_console->Header) g_bad = 1;
    ++g_searches;
    for (Node* n = g_console->Header->Parent; n; n = n->Right) if (!std::strcmp(Text((Data* const*)key), n->Key->Chars)) return n;
    return g_console->Header;
}
class CCharString; class CConsoleInputBase; template<class T> class CCountedPointer;
namespace std {
template<class A, class B> struct pair; template<class T> struct less; template<class T> struct _Select1st; template<class T> class allocator; template<class V> struct _Rb_tree_node;
template<class K, class V, class S, class C, class A> class _Rb_tree { template<class Key> _Rb_tree_node<V>* _M_find(const Key& key) const; };
typedef pair<const CCharString, CCountedPointer<CConsoleInputBase> > Input;
template<> template<> _Rb_tree_node<Input>* _Rb_tree<CCharString, Input, _Select1st<Input>, less<CCharString>, allocator<Input> >::_M_find(const CCharString& key) const { return (_Rb_tree_node<Input>*)Search(this, &key); }
}

static const void* const table[5] = { (const void*)Wrong, (const void*)Process, (const void*)Wrong, (const void*)Wrong, (const void*)Wrong };

// input: the number of the input that must run, -1 = none; message: what the user must be told, 0 = nothing
static bool Run(int n, const char* line, int input, const char* message, int searches)
{
    Input inputs[2] = { { table }, { table } }; Data keys[2], text; Node nodes[2], header; Console c, same;
    std::memset(&header, 0, sizeof header); std::memset(nodes, 0, sizeof nodes); std::memset(&c, 0xCD, sizeof c);
    keys[0].Chars = "god"; keys[1].Chars = "listall";
    for (int i = 0; i < n; ++i) { nodes[i].Key = &keys[i]; nodes[i].Object = &inputs[i]; }
    if (n) header.Parent = &nodes[0];
    if (n == 2) nodes[0].Right = &nodes[1];
    text.Chars = line; text.Length = (long)std::strlen(line); c.Line = &text; c.Header = &header; c.Size = n; same = c;
    g_console = &c; g_line = line; g_input = 0; g_message[0] = g_ran[0] = 0;
    g_used = g_live = g_bad = g_parsers = g_lists = g_bases = g_lowered = g_searches = g_messages = g_runs = 0;
    RunCommandLine(&c);
    return !g_bad && !g_live && g_parsers == 1 && g_lists == 1 && g_bases == 1 && !std::memcmp(&c, &same, sizeof c) && g_searches == searches && g_lowered == searches
        && (input < 0 ? g_runs == 0 : g_runs == 1 && g_input == &inputs[input] && !std::strcmp(g_ran, line))
        && (message ? g_messages == 1 && !std::strcmp(g_message, message) : g_messages == 0);
}

int main()
{
    static const char* sorry = "command line was not a string";
    bool ok = Run(2, "god 1", 0, 0, 1) && Run(2, "  GOD", 0, 0, 1) && Run(2, "ListAll of it", 1, 0, 1)      // known
           && Run(2, "Fly away", -1, "unknown input - Fly", 1) && Run(0, "god", -1, "unknown input - god", 1)   // unknown
           && Run(2, "", -1, 0, 0) && Run(2, "   ", -1, 0, 0)                                                    // empty
           && Run(2, "42 god", -1, sorry, 0) && Run(2, "= god", -1, sorry, 0);                                   // not a name
    std::printf(ok ? "009eb430_TEST PASS\n" : "009eb430_TEST FAIL\n");
    return ok ? 0 : 1;
}
