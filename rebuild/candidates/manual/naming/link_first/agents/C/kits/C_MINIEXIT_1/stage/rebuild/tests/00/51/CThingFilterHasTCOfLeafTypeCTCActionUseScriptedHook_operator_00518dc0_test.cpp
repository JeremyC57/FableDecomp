// Behaviour test for 0x00518DC0, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>::operator()(thing), linked with the row's object:
// true only for a thing that has interface 0xC2 and whose component for 0xC2 has the class name "CTCActionUseScriptedHook".
#include <stdio.h>
#include <string.h>

struct SText { const char* text; long length; };                                    // what a CCharString points to: text +0x0, length +0x4
struct SComponent { void* const* table; const SText* name; };
struct SEntry { long type; SComponent* component; };                                 // pair<ETCInterfaceType, CTCBase*>

static SText g_wanted;
static const void* g_open[4];                                                        // the CCharString objects that live
static int g_live = 0, g_made = 0, g_compared = 0, g_asked = 0, g_faults = 0;
static SComponent* g_asked_on = 0;
static void Open(const void* s) { if (g_live < 4) g_open[g_live] = s; else ++g_faults; ++g_live; ++g_made; }

extern "C" void __fastcall MakeText(const SText** self, int, const char* text, long length)   // CCharString::CCharString(const char*, long)
{
    if (length != -1) ++g_faults;
    g_wanted.text = text; g_wanted.length = (long)strlen(text);
    *self = &g_wanted; Open(self);
}
extern "C" void __fastcall DropText(const SText** self)                              // CCharString::~CCharString
{
    int i = 0; while (i < g_live && g_open[i] != self) ++i;
    if (i == g_live) { ++g_faults; return; }
    g_open[i] = g_open[--g_live];
}
extern "C" long __fastcall CompareText(const char* a, const char* b) { ++g_compared; return strcmp(a, b); }   // CBasicString<char>::Compare
static const SText** __fastcall ClassTypeName(SComponent* self, int, const SText** result)    // slot 22 (+0x58), CTCBase::GetClassTypeName
{
    ++g_asked; g_asked_on = self; *result = self->name; Open(result); return result;
}
static void __fastcall OtherSlot(void*) { ++g_faults; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@CompareText@8")

extern "C" bool __fastcall Filter(const void* self, int, void* thing);
#pragma comment(linker, "/alternatename:@Filter@12=??R?$CThingFilter_HasTCOfLeafType@VCTCActionUseScriptedHook@@@@QBE_NAAVCThing@@@Z")

static unsigned long g_thing[0x40], g_before[0x40];
static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }
// one call; asked: the component whose class name must be read (0: none), compared: calls of Compare
static const char* Ask(bool wanted, SComponent* asked, int compared)
{
    char filter = 0;
    g_live = g_made = g_compared = g_asked = g_faults = 0; g_asked_on = 0;
    memcpy(g_before, g_thing, sizeof g_thing);
    bool result = Filter(&filter, 0, g_thing);
    if (result != wanted) return "result";
    if (g_faults) return "a string or a slot that does not belong here";
    if (g_live) return "a string that stays";
    if (g_made != (asked ? 2 : 0)) return "number of strings";
    if (g_asked != (asked ? 1 : 0) || g_asked_on != asked) return "the component that is asked for its class name";
    if (g_compared != compared) return "calls of Compare";
    if (memcmp(g_before, g_thing, sizeof g_thing) != 0) return "write to the thing";
    return 0;
}

int main()
{
    void* table[64]; for (int i = 0; i < 64; ++i) table[i] = (void*)OtherSlot;
    table[0x58 / 4] = (void*)ClassTypeName;
    static const SText hookName = { "CTCActionUseScriptedHook", 24 }, sameLength = { "CTCActionUseScriptedHooK", 24 }, shorter = { "CTCActionUseScripted", 20 };
    SComponent hook = { table, &hookName }, other = { table, &sameLength }, base = { table, &shorter }, noName = { table, 0 }, shared = { table, &g_wanted };
    SEntry entries[5] = { { 0x10, &other }, { 0x5C, &base }, { 0xC2, &hook }, { 0xC3, &base }, { 0x110, &other } };
    const char* wrong;
    memset(g_thing, 0, sizeof g_thing);
    g_thing[0x44 / 4] = (unsigned long)entries; g_thing[0x48 / 4] = (unsigned long)(entries + 5);

    memset(g_thing + 0x20 / 4, 0xff, 0x24); g_thing[0x38 / 4] = ~4UL;                 // every interface but 0xC2
    if ((wrong = Ask(false, 0, 0)) != 0) return Fail(wrong);
    memset(g_thing + 0x20 / 4, 0, 0x24); g_thing[0x38 / 4] = 4;                       // only 0xC2
    if ((wrong = Ask(true, &hook, 1)) != 0) return Fail(wrong);
    entries[2].component = &other;                                                   // same length, other text
    if ((wrong = Ask(false, &other, 1)) != 0) return Fail(wrong);
    entries[2].component = &base;                                                    // other length: the texts are not compared
    if ((wrong = Ask(false, &base, 0)) != 0) return Fail(wrong);
    entries[2].component = &noName;                                                  // an empty string points to nothing
    if ((wrong = Ask(false, &noName, 0)) != 0) return Fail(wrong);
    entries[2].component = &shared;                                                  // both strings share one text: equal without Compare
    if ((wrong = Ask(true, &shared, 0)) != 0) return Fail(wrong);
    entries[2].component = &hook; g_thing[0x44 / 4] = (unsigned long)(entries + 2); g_thing[0x48 / 4] = (unsigned long)(entries + 3);   // one entry only
    if ((wrong = Ask(true, &hook, 1)) != 0) return Fail(wrong);
    printf("00518dc0_TEST PASS\n");
    return 0;
}
