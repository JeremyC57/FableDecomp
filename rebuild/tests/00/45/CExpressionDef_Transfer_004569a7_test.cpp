// Behaviour test for 0x004569A7: CExpressionDef::Transfer(CPersistContext&) -- hands every member of the definition to the context, in the order of the members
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
#pragma comment(linker, "/alternatename:??$Transfer@J@CPersistContext@@QAEXAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@K@CPersistContext@@QAEXAAK@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@M@CPersistContext@@QAEXAAM@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@VCDefIndex@@@CPersistContext@@QAEXAAVCDefIndex@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@W4EExpressionInventoryType@@@CPersistContext@@QAEXAAW4EExpressionInventoryType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@W4EGameEventType@@@CPersistContext@@QAEXAAW4EGameEventType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@W4EOpinionDeedType@@@CPersistContext@@QAEXAAW4EOpinionDeedType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@_N@CPersistContext@@QAEXAA_N@Z=_Unused")
extern "C" void __fastcall Function(void* self, void*, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CExpressionDef@@UAEXAAVCPersistContext@@@Z")
namespace std { template<class T> class allocator; template<class T> struct less; template<class A, class B> struct pair; template<class T, class A> class vector; template<class K, class V, class C, class A> class map; }
class CDefIndex; class CDefString; enum EGameEventType { E1 }; enum EOpinionDeedType { E2 }; enum EExpressionInventoryType { E3 };
class CPersistContext { public: template<class T> void Transfer(T& member); template<class T> void TransferVector(std::vector<T, std::allocator<T> >& member); template<class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& member); };
static unsigned char g_def[0x100]; static long g_context;
static void Say(char kind, void* self, void* member) { char text[16]; CHECK(self == &g_context); sprintf(text, "%c%x", kind, (unsigned)((unsigned char*)member - g_def)); Log(text); }
template<> void CPersistContext::Transfer<CDefString>(CDefString& member) { Say('s', this, &member); }
template<> void CPersistContext::Transfer<float>(float& member) { Say('f', this, &member); }
template<> void CPersistContext::Transfer<long>(long& member) { Say('l', this, &member); }
template<> void CPersistContext::Transfer<CDefIndex>(CDefIndex& member) { Say('i', this, &member); }
template<> void CPersistContext::Transfer<bool>(bool& member) { Say('b', this, &member); }
template<> void CPersistContext::Transfer<EGameEventType>(EGameEventType& member) { Say('e', this, &member); }
template<> void CPersistContext::Transfer<EOpinionDeedType>(EOpinionDeedType& member) { Say('o', this, &member); }
template<> void CPersistContext::Transfer<unsigned long>(unsigned long& member) { Say('u', this, &member); }
template<> void CPersistContext::Transfer<EExpressionInventoryType>(EExpressionInventoryType& member) { Say('x', this, &member); }
int main()
{
    char* const level = Here();
    memset(g_def, 0x5A, sizeof g_def); (Dirty(), Function(g_def, 0, &g_context)); EXPECT("s3c s40 s44 s48 s4c s50 s54 s58 f5c l60 s64 s68 s6c i70 e74 s78 b7c b7d b7e o80 b84 b85 b86 u88 x8c "); for (int i = 0; i < 0x100; ++i) CHECK(g_def[i] == 0x5A);
    CHECK(Here() == level);
    printf(g_fails ? "004569a7_TEST FAIL\n" : "004569a7_TEST PASS\n");
    return g_fails ? 1 : 0;
}
