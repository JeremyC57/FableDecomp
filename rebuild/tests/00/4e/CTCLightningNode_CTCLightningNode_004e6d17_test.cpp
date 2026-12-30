// Behaviour test for 0x004E6D17 CTCLightningNode::CTCLightningNode(CThing&), linked with the row's object: the base gets the owner, the three intelligent pointers are made and tables of their own put in, and the
// definition pointer, Timer and the branch vector start at zero.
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
class CThing { public: int Id; };
static char g_node[0x40];
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); };
CBaseIntelligentPointer::CBaseIntelligentPointer() { Word("pointer "); Number((char*)this - g_node); Word("; "); Put(this, 4, 0L); }        // 0x00A01B10
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Word("~pointer? "); }
class CTCBase { public: CTCBase(CThing& owner); virtual ~CTCBase(); };
static CThing g_owner;
CTCBase::CTCBase(CThing& owner) { Word((char*)this == g_node && &owner == &g_owner ? "base; " : "base? "); }
CTCBase::~CTCBase() { Word("~base? "); }
template <class T> class CCountedPointer;
class CTCLightningNode : public CTCBase {
public:
    CTCLightningNode(CThing& owner);
    class CLightningBranch;
    unsigned char Raw[0x34];
};
namespace std { template <class T> class allocator; template <class T, class A> class vector { public: ~vector(); }; }
typedef CCountedPointer<CTCLightningNode::CLightningBranch> BRANCH;
template <> std::vector<BRANCH, std::allocator<BRANCH> >::~vector() { Word("~vector? "); }
void __cdecl operator delete(void*) { Word("delete? "); }
extern "C" void* g_table[]; extern "C" void* g_thing[]; extern "C" void* g_const[];
#pragma comment(linker, "/alternatename:_g_table=??_7CTCLightningNode@@6B@")
#pragma comment(linker, "/alternatename:??1CTCLightningNode@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:_g_thing=??_7?$CIntelligentPointer@VCThing@@@@6B@")
#pragma comment(linker, "/alternatename:_g_const=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
inline void* __cdecl operator new(size_t, void* at) { return at; }

int main()
{
    memset(g_node, 0x5a, sizeof g_node);
    CTCLightningNode* node = new (g_node) CTCLightningNode(g_owner);
    CHECK((char*)node == g_node && strcmp(g_words, "base; pointer 12; pointer 20; pointer 28; ") == 0);
    CHECK(AT(void*, g_node, 0) == g_table && AT(void*, g_node, 0x0c) == g_thing && AT(void*, g_node, 0x14) == g_const && AT(void*, g_node, 0x1c) == g_thing);
    for (int at = 0x24; at < 0x38; at += 4) CHECK(AT(long, g_node, at) == 0);              // PDef, Timer, the three words of LightningBranches
    CHECK(AT(long, g_node, 4) == 0x5a5a5a5a && AT(long, g_node, 8) == 0x5a5a5a5a && AT(long, g_node, 0x38) == 0x5a5a5a5a);
    puts("004e6d17_TEST PASS");
    return 0;
}
