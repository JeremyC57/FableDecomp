// Behaviour test for 0x004E7683 CTCLightningNode's deleting destructor, linked with the row's object: the destructor runs once (vector, definition pointer, three pointers, base), bit 0 of the flags frees the object, the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[512];                                               // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 500) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCLightningNode@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCLightningNode@@UBE?AW4ETCInterfaceType@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnKill@CTCLightningNode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCLightningNode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCLightningNode@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCLightningNode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnRemove@CTCLightningNode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_UnusedSlot")
static char g_node[0x40];
class CThing;
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); long Item; };
CBaseIntelligentPointer::CBaseIntelligentPointer() { Word("pointer? "); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Word("pointer "); Number((char*)this - g_node); Word("; "); }     // 0x00A01C10
class CTCBase { public: CTCBase(CThing& owner); virtual ~CTCBase(); };
CTCBase::CTCBase(CThing&) { Word("base? "); }
CTCBase::~CTCBase() { Word((char*)this == g_node ? "base; " : "base? "); }                                               // 0x00686830
template <class T> class CCountedPointer;
class CTCLightningNode { public: class CLightningBranch; };
namespace std { template <class T> class allocator; template <class T, class A> class vector { public: ~vector(); }; }
typedef CCountedPointer<CTCLightningNode::CLightningBranch> BRANCH;
template <> std::vector<BRANCH, std::allocator<BRANCH> >::~vector() { Word((char*)this == g_node + 0x2c ? "vector; " : "vector? "); }   // 0x004E40A0
void __cdecl operator delete(void* p) { Word(p == g_node ? "delete; " : "delete? "); }
struct Counted { virtual void* Destroy(unsigned flags); virtual void Delete(); long Count; };                               // the definition object: slot 1 is called when the count reaches 0
void* Counted::Destroy(unsigned) { Word("destroy? "); return this; }
void Counted::Delete() { Word("definition; "); }
static Counted g_definition;
extern "C" void* __fastcall Destroy(void* object, int, unsigned flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCTCLightningNode@@UAEPAXI@Z")
#define MEMBERS "pointer 28; pointer 20; pointer 12; base; "

int main()
{
    Counted*& definition = *(Counted**)(g_node + 0x24);
    CHECK(Destroy(g_node, 0, 0) == g_node && strcmp(g_words, "vector; " MEMBERS) == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_node, 0, 1) == g_node && strcmp(g_words, "vector; " MEMBERS "delete; ") == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_node, 0, 2) == g_node && strcmp(g_words, "vector; " MEMBERS) == 0);
    g_words[0] = 0; g_definition.Count = 1; definition = &g_definition;
    CHECK(Destroy(g_node, 0, 0) == g_node && strcmp(g_words, "vector; definition; " MEMBERS) == 0 && definition == 0 && g_definition.Count == 0);
    g_words[0] = 0; g_definition.Count = 2; definition = &g_definition;
    CHECK(Destroy(g_node, 0, 3) == g_node && strcmp(g_words, "vector; " MEMBERS "delete; ") == 0 && definition == 0 && g_definition.Count == 1);
    puts("AUTO_TINY_004e7683_TEST PASS");
    return 0;
}
