// Behaviour test for 0x009ED190: CConsole::Initialise(char, EInputKey, const CFontBank*) -- store the toggle key and font, empty the registered-input map, register the console's own commands and the ConsoleAlpha variable, clear the history and greet the user
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMAND
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE
#define FABLE_RETAIL_CCONSOLECOMMAND_PARAMETER_CTORS
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_TYPE_CTOR_OUTOFLINE
#include "engine/CConsoleCommandBase.h"
#include "engine/CConsoleVariable.h"
class CConsoleCommandLine;
enum EInputKey { };
class CFontBank;
class CConsole {
public:
    void Initialise(char, EInputKey, const CFontBank*); void AddInput(CConsoleInputBase*); void SendMessageToUser(const CCharString&);
    static void __fastcall SetConsoleTextColour(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall SetConsoleHistoryWindowColour(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall SetConsoleClientWindowColour(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall SetConsoleHelpWindowColour(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall SetConsoleScrollBarColour(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleAddKeyBinding(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleAddStringBinding(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleCommandList(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleCommandListContainingString(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleRunScript(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleRunStringBinding(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleVariableList(CConsole&, const std::vector<CGenericVar>&);
    static void __fastcall ConsoleVariableListContainingString(CConsole&, const std::vector<CGenericVar>&);
};
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
static int g_strings;                                                          // living strings; a string is a pointer to its own text here
struct Types { int* first; int* last; int* end; };
static const char* TextOf(const void* string) { return *(const char* const*)string; }
static void Keep(void* string, const char* text) { if (!text) text = ""; char* own = (char*)malloc(strlen(text) + 1); strcpy(own, text); *(char**)string = own; ++g_strings; }
static void Fill(void* list, int count, const int* types) { Types& own = *(Types*)list; own.first = (int*)malloc(count * 4 + 4); memcpy(own.first, types, count * 4); own.last = own.end = own.first + count; }
typedef void (__fastcall *Function)(CConsole&, const std::vector<CGenericVar>&);
static int g_count, g_messages; static void* g_console; static CConsoleInputBase* g_inputs[32];
// Stand-ins.
CCharString::CCharString(const CCharString& other) { Keep(this, TextOf(&other)); }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); Keep(this, text); }
CConsoleCommandBase::CConsoleCommandBase(const CCharString& name, const EGenericVarType& type) : CConsoleInputBase(name) { Fill((char*)this + 8, 1, (const int*)&type); }
CConsoleCommandParameters::CConsoleCommandParameters(const CConsoleCommandParameters& other) { const Types& from = (const Types&)other; Fill(this, from.last - from.first, from.first); }
CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType a, EGenericVarType b, EGenericVarType c) { int t[3] = { a, b, c }; Fill(this, 3, t); }
CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType a, EGenericVarType b) { int t[2] = { a, b }; Fill(this, 2, t); }
CCharString::~CCharString() { free(*(void**)this); --g_strings; }
void CConsole::AddInput(CConsoleInputBase* input) { CHECK((void*)this == g_console && g_count < 15); if (g_count < 32) g_inputs[g_count++] = input; }
void __fastcall CConsole::ConsoleAddKeyBinding(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleAddStringBinding(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleCommandList(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleCommandListContainingString(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleRunScript(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleRunStringBinding(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleVariableList(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::ConsoleVariableListContainingString(CConsole&, const std::vector<CGenericVar>&) { }
CCharString CConsoleCommandBase::GetFormattedName() const { Log("CConsoleCommandBase::GetFormattedName", this); return *(const CCharString*)g_blob; }
CCharString CConsoleVariable::GetFormattedName() const { Log("CConsoleVariable::GetFormattedName", this); return *(const CCharString*)g_blob; }
CCharString CConsoleCommandBase::GetHelp() { Log("CConsoleCommandBase::GetHelp", this); return *(const CCharString*)g_blob; }
CCharString CConsoleVariable::GetHelp() { Log("CConsoleVariable::GetHelp", this); return *(const CCharString*)g_blob; }
CCharString CConsoleCommandBase::GetTypeAsString() const { Log("CConsoleCommandBase::GetTypeAsString", this); return *(const CCharString*)g_blob; }
CCharString CConsoleVariable::GetTypeAsString() const { Log("CConsoleVariable::GetTypeAsString", this); return *(const CCharString*)g_blob; }
bool CConsoleCommandBase::ProcessCommandLine(CCharString const &, CConsole &) { Log("CConsoleCommandBase::ProcessCommandLine", this); return false; }
bool CConsoleVariable::ProcessCommandLine(CCharString const &, CConsole &) { Log("CConsoleVariable::ProcessCommandLine", this); return false; }
void CConsole::SendMessageToUser(const CCharString& text) { CHECK(strcmp(TextOf(&text), "Try and shut up and get on with your work.") == 0 && g_count == 15); ++g_messages; }
void __fastcall CConsole::SetConsoleClientWindowColour(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::SetConsoleHelpWindowColour(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::SetConsoleHistoryWindowColour(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::SetConsoleScrollBarColour(CConsole&, const std::vector<CGenericVar>&) { }
void __fastcall CConsole::SetConsoleTextColour(CConsole&, const std::vector<CGenericVar>&) { }
template<> void std::_List_base<CConsoleCommandLine, std::allocator<CConsoleCommandLine> >::clear() { void** head = *(void***)this; CHECK(this == (void*)((char*)g_console + 0x4C) && g_count == 15); head[0] = head[1] = head; strcat(g_log, "Clear "); }
template <class T> void CConsoleCommand<T>::CallCommandFunction(const std::vector<CGenericVar>&) const { }
template void CConsoleCommand<CConsole>::CallCommandFunction(const std::vector<CGenericVar>&) const;

static const struct { const char* name; Function function; const char* types; } g_expected[14] = {
    { "BindString", CConsole::ConsoleAddStringBinding, "55" },
    { "RunBoundString", CConsole::ConsoleRunStringBinding, "5" },
    { "BindKey", CConsole::ConsoleAddKeyBinding, "55" },
    { "RunScript", CConsole::ConsoleRunScript, "5" },
    { "ConsoleListContaining", CConsole::ConsoleConsoleListContainingString, "5" },
    { "CommandList", CConsole::ConsoleCommandList, "" },
    { "CommandListContaining", CConsole::ConsoleCommandListContainingString, "5" },
    { "VarList", CConsole::ConsoleVariableList, "" },
    { "VarListContaining", CConsole::ConsoleVariableListContainingString, "5" },
    { "SetConsoleTextColour", CConsole::SetConsoleTextColour, "222" },
    { "SetConsoleHistoryWindowColour", CConsole::SetConsoleHistoryWindowColour, "222" },
    { "SetConsoleClientWindowColour", CConsole::SetConsoleClientWindowColour, "222" },
    { "SetConsoleHelpWindowColour", CConsole::SetConsoleHelpWindowColour, "222" },
    { "SetConsoleScrollBarColour", CConsole::SetConsoleScrollBarColour, "222" },
};
static void Test()
{
    for (int run = 0; run < 2; ++run) {                                           // the second time with a full map and a full history
        char* memory = Memory(0xAB); g_count = g_messages = g_strings = 0; g_console = memory;
        void** header = (void**)calloc(1, 0x20); header[2] = header[3] = header; void** history = (void**)calloc(1, 0x20); history[0] = history[1] = history;
        if (run) { void** node = (void**)calloc(1, 0x1C); node[1] = header; Keep(node + 4, "Old"); header[1] = header[2] = header[3] = node;
            void** line = (void**)calloc(1, 0x20); line[0] = line[1] = history; history[0] = history[1] = line; }
        At<void*>(memory, 0x40) = header; At<int>(memory, 0x44) = run; At<void*>(memory, 0x4C) = history;
        ((CConsole*)memory)->Initialise('~', (EInputKey)41, (const CFontBank*)g_blob);
        CHECK(At<char>(memory, 0x6C) == '~' && At<int>(memory, 0x70) == 41 && At<void*>(memory, 0x74) == g_blob);
        CHECK(header[1] == 0 && header[2] == header && header[3] == header && At<int>(memory, 0x44) == 0);
        CHECK(history[0] == history && history[1] == history && At<void*>(memory, 0x60) == history); EXPECT("Clear ");
        CHECK(g_count == 15 && g_messages == 1 && g_strings == 15);               // every temporary string is gone again
        for (int i = 0; i < 14; ++i) {
            char* input = (char*)g_inputs[i]; CHECK(strcmp(TextOf(input + 4), g_expected[i].name) == 0); CHECK(At<void*>(input, 0x14) == memory && At<Function>(input, 0x18) == g_expected[i].function);
            Types& types = At<Types>(input, 8); int n = (int)strlen(g_expected[i].types); CHECK(types.last - types.first == n && *(void***)input == *(void***)g_inputs[0]);
            for (int k = 0; k < n && k < types.last - types.first; ++k) CHECK(types.first[k] == g_expected[i].types[k] - '0');
        }
        char* alpha = (char*)g_inputs[14]; CHECK(strcmp(TextOf(alpha + 4), "ConsoleAlpha") == 0 && At<int>(alpha, 8) == 1 && At<void*>(alpha, 0xC) == memory + 0x7C && *(void***)alpha != *(void***)g_inputs[0]);
    }
}

int main()
{
    Test();
    printf(g_fails ? "009ed190_TEST FAIL\n" : "009ed190_TEST PASS\n");
    return g_fails ? 1 : 0;
}
