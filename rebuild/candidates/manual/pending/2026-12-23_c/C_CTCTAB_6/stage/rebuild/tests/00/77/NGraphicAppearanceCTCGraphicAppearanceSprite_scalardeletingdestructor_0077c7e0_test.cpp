// Behaviour test for 0x0077C7E0 NGraphicAppearance::CTCGraphicAppearanceSprite::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the calls that the function makes, in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x400];
static char* g_obj; static char g_log[2048]; static bool g_quiet;
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
// A stand-in of a base with bases of its own notes one line for all of them.
static void Instead(const char* what, const void* where) { g_log[0] = 0; Log(what, where); }
static char g_ran[128]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 126) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
struct Node { Node* next; Node* prev; };                        // a list's own node
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran: B = CTCBase, P = another base, D = the class's own.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void NGraphicAppearance::CTCGraphicAppearanceSprite::FrameUpdate() { Ran('D'); }
CCharString NGraphicAppearance::CTCGraphicAppearanceSprite::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType NGraphicAppearance::CTCGraphicAppearanceSprite::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
void NGraphicAppearance::CAGraphicAppearanceComponent::GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo, std::allocator<NGraphicAppearance::CMeshInfo> > &) const { Ran('P'); }
void NGraphicAppearance::CTCGraphicAppearanceSprite::GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo, std::allocator<NGraphicAppearance::CMeshInfo> > &) const { Ran('D'); }
void NGraphicAppearance::CAGraphicAppearanceComponent::GetTexturesUsed(std::vector<long, std::allocator<long> > &) const { Ran('P'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool NGraphicAppearance::CTCGraphicAppearanceSprite::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool NGraphicAppearance::CAGraphicAppearanceComponent::IsAppearanceSentEveryRenderFrame() { Ran('P'); return false; }
bool NGraphicAppearance::CTCGraphicAppearanceSprite::IsAppearanceSentEveryRenderFrame() { Ran('D'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void NGraphicAppearance::CTCGraphicAppearanceSprite::OnAppearanceClear() { Ran('D'); }
bool NGraphicAppearance::CTCGraphicAppearanceSprite::OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, NGraphicAppearance::CGraphicAppearanceDrawInfo const &) { Ran('D'); return false; }
void NGraphicAppearance::CTCGraphicAppearanceSprite::OnCreate() { Ran('D'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void NGraphicAppearance::CTCGraphicAppearance::RegisterComponent(CAGraphicAppearanceComponent& component) { CHECK((void*)this == (void*)g_blob); Log("register+", &component); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent(CAGraphicAppearanceComponent& component) { CHECK((void*)this == (void*)g_blob); Log("unregister+", &component); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { Log("string-", this); }
void CTCBase::FrameUpdate() { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    At<void*>(g_thing, 0x64) = g_blob;                               // CThing::PTCGraphicAppearance
    void* p = malloc(sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite)); memset(p, 0xAB, sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    NGraphicAppearance::CTCGraphicAppearanceSprite* component = new (p) NGraphicAppearance::CTCGraphicAppearanceSprite(thing);
    g_log[0] = 0; g_quiet = false;
    component->~CTCGraphicAppearanceSprite();                                          // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "unregister+c base-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    g_quiet = false; g_log[0] = 0; memset(p, 0xAB, sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite)); component = new (p) NGraphicAppearance::CTCGraphicAppearanceSprite(thing);
    g_log[0] = 0; g_quiet = false;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "unregister+c base-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("0077c7e0_TEST PASS\n");
    return 0;
}
