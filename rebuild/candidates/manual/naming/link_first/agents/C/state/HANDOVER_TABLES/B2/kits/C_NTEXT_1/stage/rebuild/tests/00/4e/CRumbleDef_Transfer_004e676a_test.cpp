// Behaviour test for 0x004E676A: CRumbleDef::Transfer(CPersistContext&) -- hands every member of the definition to the context, in the order of the members
// The order of the calls, the members they get and the kind of each.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$TransferMap@MW4EQuakeLength@@@CPersistContext@@QAEXAAV?$map@W4EQuakeLength@@MU?$less@W4EQuakeLength@@@std@@V?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$TransferMap@MW4EQuakeStrength@@@CPersistContext@@QAEXAAV?$map@W4EQuakeStrength@@MU?$less@W4EQuakeStrength@@@std@@V?$allocator@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@@std@@@Z=_Unused")
extern "C" void __fastcall Function(void* self, void*, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CRumbleDef@@UAEXAAVCPersistContext@@@Z")
namespace std { template<class T> class allocator; template<class T> struct less; template<class A, class B> struct pair; template<class T, class A> class vector; template<class K, class V, class C, class A> class map; }
enum EQuakeStrength { E1 }; enum EQuakeLength { E2 };
class CPersistContext { public: template<class T> void Transfer(T& member); template<class T> void TransferVector(std::vector<T, std::allocator<T> >& member); template<class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& member); };
static unsigned char g_def[0x100]; static long g_context;
static void Say(char kind, void* self, void* member) { char text[16]; CHECK(self == &g_context); sprintf(text, "%c%x", kind, (unsigned)((unsigned char*)member - g_def)); Log(text); }
template<> void CPersistContext::TransferMap<float, EQuakeStrength>(std::map<EQuakeStrength, float, std::less<EQuakeStrength>, std::allocator<std::pair<const EQuakeStrength, float> > >& member) { Say('s', this, &member); }
template<> void CPersistContext::TransferMap<float, EQuakeLength>(std::map<EQuakeLength, float, std::less<EQuakeLength>, std::allocator<std::pair<const EQuakeLength, float> > >& member) { Say('l', this, &member); }
int main()
{
    char* const level = Here();
    memset(g_def, 0x5A, sizeof g_def); (Dirty(), Function(g_def, 0, &g_context)); EXPECT("s28 l34 "); for (int i = 0; i < 0x100; ++i) CHECK(g_def[i] == 0x5A);
    CHECK(Here() == level);
    printf(g_fails ? "004e676a_TEST FAIL\n" : "004e676a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
