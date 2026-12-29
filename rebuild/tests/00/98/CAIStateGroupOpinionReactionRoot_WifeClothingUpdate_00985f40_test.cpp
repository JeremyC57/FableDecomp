// Behaviour test for 0x00985F40: CAIStateGroup_OpinionReactionRoot::WifeClothingUpdate(attitude)
// No wife component, nothing noticed, a line that is not finished, one that is: every category and attitude picks its two strings; the notice is cleared only after a finished line; each copy of a string is destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* self, void*, int attitude);
#pragma comment(linker, "/alternatename:@Function@12=?WifeClothingUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NW4EOpinionAttitudeType@@@Z")
extern "C" { long g_stems[16], g_attitudes[18]; } static char g_creature[0x60], g_wife[0x10]; static long g_entries[3][2]; static void* g_brain[7]; static void* g_self[2]; static int g_category, g_attitude, g_noticed, g_said; static void* g_line;
extern "C" bool __fastcall Noticed(void* self, void*, int* category) { CHECK(self == g_wife); Log("noticed"); *category = g_category; return g_noticed != 0; }
extern "C" void* __fastcall Copy(long* self, void*, const long* other) { CHECK(other == g_stems + g_category); g_line = self; *self = *other; Log("copy"); return self; }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return g_wife + 1; }
extern "C" const void* __fastcall Append(long* self, void*, const long* other) { CHECK(self == g_line && other == g_attitudes + g_attitude); *self += *other; Log("append"); return self; }
extern "C" int __fastcall Say(void* self, void*, const long* line) { CHECK(self == g_self && line == g_line && *line == 100 + g_category + 1000 * (g_attitude + 1)); Log("say"); return g_said; }
extern "C" void __fastcall Clear(void* self, void*, const int* category) { CHECK(self == g_wife && *category == g_category); Log("clear"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_line); Log("destroy"); }
#pragma comment(linker, "/alternatename:?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z=@Noticed@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@Append@12")
#pragma comment(linker, "/alternatename:?SayToThingReactingTo@CAIStateGroup_OpinionReactionRoot@@AAE?AW4EAIActionReturn@@ABVCCharString@@@Z=@Say@12")
#pragma comment(linker, "/alternatename:?ClearAppearanceChangedNoticed@CTCWife@@QAEXAAW4EWifeAppearanceCategories@@@Z=@Clear@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:?WifeAppearanceDialogueGroupStemNames@CTCWife@@0QBVCCharString@@B=_g_stems")
#pragma comment(linker, "/alternatename:?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B=_g_attitudes")
int main()
{
    int i; for (i = 0; i < 16; ++i) g_stems[i] = 100 + i; for (i = 0; i < 18; ++i) g_attitudes[i] = 1000 * (i + 1); g_self[1] = g_brain; g_brain[6] = g_creature; At<void*>(g_creature, 0x44) = g_entries[0]; At<void*>(g_creature, 0x48) = g_entries[2]; g_entries[0][0] = 0xd6; g_entries[1][0] = 0xd7; g_entries[1][1] = (long)g_wife;
    At<long>(g_creature, 0x38) = ~0x800000; CHECK(!Function(g_self, 0, 1)); EXPECT(""); At<long>(g_creature, 0x38) = 0x800000; CHECK(!Function(g_self, 0, 1)); EXPECT("noticed "); g_noticed = 1;
    for (g_category = 0; g_category < 16; ++g_category) for (g_attitude = 0; g_attitude < 18; ++g_attitude) for (g_said = 0; g_said < 5; ++g_said) { CHECK(Function(g_self, 0, g_attitude) == (g_said == 2)); EXPECT(g_said == 2 ? "noticed copy append say clear destroy " : "noticed copy append say destroy "); }
    g_category = 0; g_entries[1][0] = 0xd8; g_entries[2][1] = (long)g_wife; g_noticed = 0; g_entries[1][1] = 0; CHECK(!Function(g_self, 0, 1)); EXPECT("noticed ");                // the component behind the found one is taken when the type does not fit
    printf(g_fails ? "00985f40_TEST FAIL\n" : "00985f40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
