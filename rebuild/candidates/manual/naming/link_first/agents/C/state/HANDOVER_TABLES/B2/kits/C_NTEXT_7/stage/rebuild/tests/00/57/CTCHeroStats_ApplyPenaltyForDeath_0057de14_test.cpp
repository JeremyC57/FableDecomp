// Behaviour test for 0x0057DE14: CTCHeroStats::ApplyPenaltyForDeath() -- takes the renown and the money that the definition names off the hero
// Both amounts always go down, whatever their sign; the definition manager is asked twice.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ApplyPenaltyForDeath@CTCHeroStats@@QAEXXZ")
static unsigned char g_stats[0x40], g_manager[0x100], g_def[0x80]; static long g_renown, g_money;
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_stats); Log("manager"); return g_manager; }
extern "C" void __fastcall Renown(void* self, void*, long amount) { CHECK(self == g_stats); g_renown = amount; Log("renown"); At<long>(g_def, 0x58) += 5; }       // the money is read after this call
extern "C" void __fastcall Money(void* self, void*, long amount, bool show) { CHECK(self == g_stats && show); g_money = amount; Log("money"); }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?AddRenown@CTCHeroStats@@QAEXJ@Z=@Renown@12")
#pragma comment(linker, "/alternatename:?AddMoney@CTCHeroStats@@QAEXJ_N@Z=@Money@16")
int main()
{
    static const long amounts[] = { 0, 1, -1, 250, -250, 0x7FFFFFFF, -5000 };
    for (int r = 0; r < 7; ++r) for (int m = 0; m < 7; ++m) {
        memset(g_def, 0x11, sizeof g_def); At<void*>(g_manager, 0xDC) = g_def; At<long>(g_def, 0x54) = amounts[r]; At<long>(g_def, 0x58) = amounts[m] - 5;
        Function(g_stats); EXPECT("manager renown manager money "); CHECK(g_renown == -(amounts[r] < 0 ? -amounts[r] : amounts[r]) && g_money == -(amounts[m] < 0 ? -amounts[m] : amounts[m]));
    }
    printf(g_fails ? "0057de14_TEST FAIL\n" : "0057de14_TEST PASS\n");
    return g_fails ? 1 : 0;
}
