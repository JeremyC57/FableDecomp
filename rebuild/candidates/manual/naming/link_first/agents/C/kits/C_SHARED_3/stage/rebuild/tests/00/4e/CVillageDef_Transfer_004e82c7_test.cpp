// Behaviour test for 0x004E82C7: CVillageDef::Transfer(CPersistContext&)
// It links the row's own object. Expected: 43 members, each handed once to the transfer function of its type; order, places and functions are read from the code of Fable.exe.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
enum EVillageStanceToHero { }; enum EVillageTaskType { };
class CDefString; class CCharString;
namespace std { template <class T> class allocator; template <class T, class A> class vector; }
static int g_fails, g_count; static int g_context[4], g_object[0x10C / 4 + 2];
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Step { char kind; int place; };                                              // t vector of tasks, d CDefString, e EVillageStanceToHero, l long, v vector of long, b bool, s CCharString
static const Step g_steps[] = {
    { 't', 0x28 }, { 'd', 0x34 }, { 'e', 0x38 }, { 'l', 0x3C }, { 'l', 0x40 }, { 'l', 0xB4 }, { 'l', 0xB8 }, { 'l', 0xBC }, { 'l', 0xC0 }, { 'l', 0xC4 },
    { 'l', 0xC8 }, { 'l', 0xCC }, { 'l', 0xD0 }, { 'l', 0xD4 }, { 'l', 0xD8 }, { 'l', 0xDC }, { 'l', 0xE0 }, { 'v', 0x44 }, { 'l', 0x50 }, { 'v', 0x54 },
    { 'l', 0x60 }, { 'v', 0x64 }, { 'l', 0x70 }, { 'v', 0x74 }, { 'l', 0x80 }, { 'v', 0x84 }, { 'l', 0x90 }, { 'v', 0x94 }, { 'l', 0xA0 }, { 'v', 0xA4 },
    { 'l', 0xB0 }, { 'b', 0xE4 }, { 'b', 0xE5 }, { 'b', 0xE6 }, { 's', 0xE8 }, { 's', 0xEC }, { 's', 0xF0 }, { 's', 0xF4 }, { 'l', 0xF8 }, { 'l', 0xFC },
    { 'l', 0x100 }, { 'l', 0x104 }, { 'l', 0x108 },
};
static void Record(void* context, void* member, char kind)
{
    CHECK(context == g_context && g_count < 43);
    if (g_count < 43 && (g_steps[g_count].kind != kind || (char*)member - (char*)(g_object + 1) != g_steps[g_count].place)) { ++g_fails; printf("step %d: %c at %X, expected %c at %X\n", g_count, kind, (int)((char*)member - (char*)(g_object + 1)), g_steps[g_count].kind, g_steps[g_count].place); }
    ++g_count;
}
class CPersistContext { public: template <class T> void Transfer(T& member); template <class T> void TransferVector(std::vector<T, std::allocator<T> >& member); };
template <> void CPersistContext::Transfer<CDefString>(CDefString& m) { Record(this, &m, 'd'); }
template <> void CPersistContext::Transfer<EVillageStanceToHero>(EVillageStanceToHero& m) { Record(this, &m, 'e'); }
template <> void CPersistContext::Transfer<long>(long& m) { Record(this, &m, 'l'); }
template <> void CPersistContext::Transfer<bool>(bool& m) { Record(this, &m, 'b'); }
template <> void CPersistContext::Transfer<CCharString>(CCharString& m) { Record(this, &m, 's'); }
template <> void CPersistContext::TransferVector<long>(std::vector<long, std::allocator<long> >& m) { Record(this, &m, 'v'); }
template <> void CPersistContext::TransferVector<EVillageTaskType>(std::vector<EVillageTaskType, std::allocator<EVillageTaskType> >& m) { Record(this, &m, 't'); }
extern "C" void __fastcall Function(void* object, int, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CVillageDef@@UAEXAAVCPersistContext@@@Z")
int main()
{
    CHECK(sizeof g_steps / sizeof g_steps[0] == 43);
    memset(g_object, 0x5A, sizeof g_object); static int before[sizeof g_object / 4]; memcpy(before, g_object, sizeof before);
    for (int round = 1; round <= 2; ++round) { g_count = 0; Function(g_object + 1, 0, g_context); CHECK(g_count == 43); CHECK(!memcmp(before, g_object, sizeof before)); }
    printf(g_fails ? "004e82c7_TEST FAIL\n" : "004e82c7_TEST PASS\n");
    return g_fails ? 1 : 0;
}
