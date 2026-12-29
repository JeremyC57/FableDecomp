// Behaviour test for 0x0121E260: the initializer of CTCWife::WifeAppearanceDialogueGroupStemNames
// The object's own initializer has run before main: sixteen strings in the order of the table, each from its text and with the length -1. The destructor of the table is registered: it runs at the exit, not before.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" { extern long g_table[16]; }                                                                    // the table of the row's object
#pragma comment(linker, "/alternatename:_g_table=?WifeAppearanceDialogueGroupStemNames@CTCWife@@0QBVCCharString@@B")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Construct@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
static int g_built, g_destroyed; static const char* g_texts[16];
extern "C" void* __fastcall Construct(long* self, void*, const char* text, long length) { CHECK(g_built < 16 && self == g_table + g_built && length == -1); if (g_built < 16) g_texts[g_built] = text; ++g_built; return self; }
extern "C" void __fastcall Destroy(void*) { ++g_destroyed; }
int main()
{
    static const char* const names[16] = { "GENERAL", "HEAD", "BODY", "HANDS", "LEGS", "FEET", "HAIR", "BEARD", "MOUSTACHE", "TATTOO", "FATNESS", "THINNER", "MORESCARS", "BALDNESS", "NAKED", "BARETORSO" };
    CHECK(g_built == 16 && g_destroyed == 0); for (int i = 0; i < 16; ++i) { char want[80]; sprintf(want, "TEXT_AI_WIFE_OPINION_ACT_CLOTHING_%s_", names[i]); CHECK(g_texts[i] && !strcmp(g_texts[i], want)); }
    printf(g_fails ? "0121e260_TEST FAIL\n" : "0121e260_TEST PASS\n");
    return g_fails ? 1 : 0;
}
