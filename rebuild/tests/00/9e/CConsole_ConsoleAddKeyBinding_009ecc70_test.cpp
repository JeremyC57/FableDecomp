// Behaviour test for 0x009ECC70 CConsole::ConsoleAddKeyBinding(CConsole&, const std::vector<CGenericVar>&), linked with the row's object (the test only
// declares the function and defines the string members and the map's operator[]): the first character of argument 0 names the entry of the binding map
// (+0x04) that takes the text of argument 1. A key text without data gives the character at CCharString::NullChar, 0. The string copies are all destroyed.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[32]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 31) { g_log[n] = c; g_log[n + 1] = 0; } }
class CCharStringData { public: const char* Data; };
class CCharString { public:
    CCharString() : PStringData(0) { } CCharString(const CCharString& other); ~CCharString(); const CCharString& operator=(const CCharString& other);
    CCharStringData* PStringData;
protected:
    static const char NullChar;                                 // the row reads this byte, 0x0129AAF4 in retail
};
const char CCharString::NullChar = 0;
static int g_live = 0; static const void* g_assigned = 0;
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { Log('C'); ++g_live; }                      // 0x0099EC30
CCharString::~CCharString() { Log('D'); --g_live; PStringData = (CCharStringData*)1; }                                            // 0x0099EAE0
const CCharString& CCharString::operator=(const CCharString& other) { Log('='); g_assigned = this; PStringData = other.PStringData; return *this; }   // 0x0099EFB0
struct SVar { void* Vtable; long Type; CCharStringData* ValString; long Rest[4]; };                                               // CGenericVar, 0x1c bytes
class CGenericVar { public: SVar Var; };
namespace std {
template <class T> class allocator; template <class T> struct less; template <class A, class B> struct pair;
template <class T, class A = allocator<T> > class vector { public: T* First; T* Last; T* End; };
template <class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map { public: long Data[3]; T& operator[](const K& key); };
}
typedef std::map<char, CCharString> Bindings;
class CConsole { public: void* Vtable; Bindings KeyBindingMap; long Rest[8]; static void __fastcall ConsoleAddKeyBinding(CConsole& console, const std::vector<CGenericVar>& args); };
static CConsole g_console; static CCharStringData* g_bound[256]; static int g_key = -1;
template <> CCharString& Bindings::operator[](const char& key)                                                                    // 0x009EFCF0
{
    Log('['); if ((void*)this != (char*)&g_console + 4) Log('!'); g_key = (unsigned char)key;
    return *(CCharString*)&g_bound[(unsigned char)key];
}
static bool Bind(CCharStringData* key, CCharStringData* command, int want)
{
    SVar vars[4]; int i; for (i = 0; i < 4; ++i) { memset(&vars[i], 0x5A, sizeof(SVar)); vars[i].ValString = (CCharStringData*)(0x5000 + i); }
    vars[0].ValString = key; vars[1].ValString = command; std::vector<CGenericVar> args; args.First = (CGenericVar*)vars; args.Last = args.End = args.First + 2;
    g_log[0] = 0; g_live = 0; g_key = -1; g_assigned = 0; g_bound[want] = (CCharStringData*)0x77;
    CConsole::ConsoleAddKeyBinding(g_console, args);
    return g_key == want && g_bound[want] == command && g_assigned == &g_bound[want] && g_live == 0 && vars[0].ValString == key && vars[1].ValString == command;
}
int main()
{
    CCharStringData q = { "quit" }, high = { "\xe4x" }, empty = { "" }, command = { "exit" };
    CHECK(sizeof(SVar) == 0x1c);
    CHECK(Bind(&q, &command, 'q') && strcmp(g_log, "CC[=DD") == 0);
    CHECK(Bind(&q, &high, 'q'));                                // a second binding takes the place of the first
    CHECK(Bind(&high, &command, 0xe4));
    CHECK(Bind(&empty, &command, 0));
    CHECK(Bind(0, &command, 0));                                // no key text: NullChar
    CHECK(Bind(&q, 0, 'q'));                                    // no command text: bound as it is
    printf("009ecc70_TEST PASS\n");
    return 0;
}
