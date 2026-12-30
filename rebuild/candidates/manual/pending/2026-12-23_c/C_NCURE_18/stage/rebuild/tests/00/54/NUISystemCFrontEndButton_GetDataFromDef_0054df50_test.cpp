// Behaviour test for 0x0054DF50 NUISystem::CFrontEndButton::GetDataFromDef(), linked with the row's object: the definition's action becomes one more default action, a movie action (0x41) with the movie's file name as
// its only parameter; the input delay is taken over and the definition is given back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

class CWideString { public: CWideString(const CWideString& other); ~CWideString(); const void* Data; };
static int g_live = 0;
CWideString::CWideString(const CWideString& other) : Data(other.Data) { ++g_live; }                       // 0x0099B720
CWideString::~CWideString() { --g_live; }                                                                  // 0x0099B510
struct List { List* Next; List* Prev; void** Param; };
namespace NUISystem { class CAction { public: CAction(); long Type; List* Params; List* Things; bool Valid; }; }
static List g_params[4]; static int g_actions = 0;
NUISystem::CAction::CAction() : Type(-1), Params(&g_params[g_actions]), Things(0), Valid(true) { Params->Next = Params->Prev = Params; ++g_actions; }                       // 0x0042BE50
template <class T> class CCountedPointer { public: static void __fastcall DeleteData(void* data); };
template <> void __fastcall CCountedPointer<NUISystem::CAction>::DeleteData(void*) { Word("DeleteData? "); }
void* __cdecl operator new(size_t size) { Word("new "); Number((long)size); Word("; "); return malloc(size); }
void __cdecl operator delete(void*) { Word("delete? "); }
static char g_def[0x228], g_button[0x1b8]; static void* g_defTable[4]; static void* g_buttonTable[112];
static void* __fastcall LoadAndReturnDef(void* self, int, void** result) { Word(self == g_button ? "load; " : "load? "); Put(g_def, 4, AT(long, g_def, 4) + 1); *result = g_def; return result; }
static void __fastcall DeleteDef(void* self) { Word(self == g_def ? "def gone; " : "def? "); }
namespace NUISystem { class CFrontEndButton { public: void GetDataFromDef(); }; }
static void Run(long action, long references)
{
    Put(g_def, 0xc4, action); Put(g_def, 4, references); g_words[0] = 0; g_live = 0; Put(g_button, 0x18c, 0.0f);
    ((NUISystem::CFrontEndButton*)g_button)->GetDataFromDef();
}
struct SCounted { NUISystem::CAction* Data; long* Info; };

int main()
{
    int i; for (i = 0; i < 4; ++i) g_defTable[i] = (void*)UnusedSlot; for (i = 0; i < 112; ++i) g_buttonTable[i] = (void*)UnusedSlot;
    g_defTable[1] = (void*)DeleteDef; g_buttonTable[108] = (void*)LoadAndReturnDef;
    int movie = 0; Put(g_def, 0, (void*)g_defTable); Put(g_def, 0x184, 0.75f); Put(g_def, 0x1d8, &movie); Put(g_button, 0, (void*)g_buttonTable);
    Run(0, 0);                                                                                              // no action; the last reference to the definition goes
    CHECK(strcmp(g_words, "load; def gone; ") == 0 && AT(float, g_button, 0x18c) == 0.75f && AT(long, g_button, 0x198) == 0 && g_actions == 0);
    Run(7, 1);                                                                                              // an action that is no movie
    SCounted* actions = AT(SCounted*, g_button, 0x198);
    CHECK(strcmp(g_words, "load; new 16; new 12; ") == 0 && AT(long, g_def, 4) == 1 && AT(SCounted*, g_button, 0x19c) == actions + 1);
    CHECK(actions[0].Data->Type == 7 && actions[0].Info[0] == 1 && actions[0].Info[2] == (long)actions[0].Data && actions[0].Data->Params->Next == actions[0].Data->Params);
    Run(0x41, 1);                                                                                           // a movie: the file name goes with it
    actions = AT(SCounted*, g_button, 0x198);
    CHECK(strcmp(g_words, "load; new 16; new 12; new 12; ") == 0 && AT(SCounted*, g_button, 0x19c) == actions + 2 && g_live == 1 && AT(float, g_button, 0x18c) == 0.75f);
    CHECK(actions[0].Data->Type == 7 && actions[0].Info[0] == 1 && actions[1].Data->Type == 0x41 && actions[1].Info[0] == 1);
    List* params = actions[1].Data->Params;
    CHECK(params->Next != params && params->Next->Next == params && params->Prev == params->Next && params->Next->Prev == params);
    CHECK(params->Next->Param[1] == (void*)4 && params->Next->Param[2] == &movie);                          // a string parameter
    puts("0054df50_TEST PASS");
    return 0;
}
