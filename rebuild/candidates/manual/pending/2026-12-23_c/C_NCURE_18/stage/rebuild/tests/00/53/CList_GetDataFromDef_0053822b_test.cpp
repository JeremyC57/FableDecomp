// Behaviour test for 0x0053822B NUISystem::CList::GetDataFromDef(), linked with the row's object: flags, delay, offsets and alpha come from the definition, and the children are sorted into scrolling ones (with a
// visibility flag each) and those the definition names as fixed.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
namespace std { void* __fastcall __copy_trivial(const void* first, const void* last, void* to) { size_t n = (const char*)last - (const char*)first; if (n) memmove(to, first, n); return (char*)to + n; } }   // 0x00405BA0
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }
static char g_def[0x228], g_list[0x200]; static void* g_defTable[4]; static void* g_listTable[112];
static void* __fastcall LoadAndReturnDef(void* self, int, void** result) { Word(self == g_list ? "load; " : "load? "); Put(g_def, 4, AT(long, g_def, 4) + 1); *result = g_def; return result; }
static void __fastcall DeleteDef(void* self) { Word(self == g_def ? "def gone; " : "def? "); }
namespace NUISystem { class CList { public: void GetDataFromDef(); }; }
static void Run(int wrapping, int inverted, int scrolling, unsigned long* fixed, int fixedCount, void** children, int childCount, long references)
{
    memset(g_list, 0, sizeof g_list); Put(g_list, 0, (void*)g_listTable); g_list[0x12e] = 1; g_words[0] = 0; g_list[0x1f9] = 0x5a;
    g_def[0x140] = (char)wrapping; g_def[0x141] = (char)inverted; g_def[0x14b] = (char)scrolling; Put(g_def, 4, references);
    Put(g_def, 0x94, fixed); Put(g_def, 0x98, fixed + fixedCount); Put(g_def, 0x9c, fixed + fixedCount);
    Put(g_list, 0xb0, children); Put(g_list, 0xb4, children + 2 * childCount); Put(g_list, 0xb8, children + 2 * childCount);
    ((NUISystem::CList*)g_list)->GetDataFromDef();
}

int main()
{
    int i; for (i = 0; i < 4; ++i) g_defTable[i] = (void*)UnusedSlot; for (i = 0; i < 112; ++i) g_listTable[i] = (void*)UnusedSlot;
    g_defTable[1] = (void*)DeleteDef; g_listTable[108] = (void*)LoadAndReturnDef; Put(g_def, 0, (void*)g_defTable);
    Put(g_def, 0x142, 2.5f); Put(g_def, 0x146, -1.0f); g_def[0x14a] = (char)204; Put(g_def, 0x184, 0.25f);
    static char objects[40]; static void* children[80]; for (i = 0; i < 40; ++i) { children[2 * i] = objects + i; children[2 * i + 1] = 0; }
    unsigned long fixed[3] = { 3, 0, 36 };
    Run(1, 0, 1, fixed, 3, children, 40, 0);
    CHECK(g_list[0x12e] == (1 | 8 | 0x10) && AT(float, g_list, 0x1ec) == 0.25f && strcmp(g_words, "load; def gone; ") == 0);
    CHECK(AT(float, g_list, 0x188) == 2.5f && AT(float, g_list, 0x18c) == -1.0f && AT(float, g_list, 0x190) == -2.5f && AT(float, g_list, 0x194) == -1.0f);   // PositionOffset, the one to use mirrored
    CHECK(fabs(AT(float, g_list, 0x198) - 0.8f) < 1e-6f && AT(float, g_list, 0x19c) == AT(float, g_list, 0x198));
    CHECK(AT(float, g_list, 0x1f0) == 2.5f && AT(float, g_list, 0x1f4) == -1.0f && (unsigned char)g_list[0x1f8] == 204 && g_list[0x1f9] == 0x5a);
    void** scrolling = AT(void**, g_list, 0x164); void** still = AT(void**, g_list, 0x170);
    CHECK(AT(void**, g_list, 0x168) == scrolling + 37 && AT(void**, g_list, 0x174) == still + 3 && still[0] == objects && still[1] == objects + 3 && still[2] == objects + 36);
    int at = 0; for (i = 0; i < 40; ++i) if (i != 0 && i != 3 && i != 36) CHECK(scrolling[at++] == objects + i);
    char* visible = AT(char*, g_list, 0x1c8); CHECK(AT(char*, g_list, 0x1cc) == visible + 37);
    for (i = 0; i < 37; ++i) CHECK(visible[i] == 1);
    Run(0, 1, 0, fixed, 0, children, 1, 1);                                                                                 // no fixed ones, the definition is still used elsewhere
    CHECK(g_list[0x12e] == (1 | 0x20) && strcmp(g_words, "load; ") == 0 && AT(long, g_def, 4) == 1 && AT(void**, g_list, 0x164)[0] == objects && AT(long, g_list, 0x170) == 0);
    puts("0053822b_TEST PASS");
    return 0;
}
