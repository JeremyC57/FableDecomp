// Behaviour test for 0x0077C3E0 NGraphicAppearance::CTCGraphicAppearanceSprite::CTCGraphicAppearanceSprite(CThing&). It links the row's own object, runs the constructor, calls every function of the class table and deletes the object.
// Expected values from Fable.exe: the calls that the constructor makes and the bytes that it writes; the owner of each slot of the class table 0x0126AE78 and 0x0126AE94; the calls of the
// deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset of the object.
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
// The object after the constructor, byte by byte: -- not written, tt a class table, pp a block of malloc, ** written by a base or member constructor (a stand-in here).
static const char g_image[] =
    "************************tttttttt"      // +0x0
    "00000000000000000000000000000000"      // +0x10
    "000000000000803f00------00000000";      // +0x20
static bool ImageIs(const unsigned char* p)
{
    for (int i = 0; g_image[2 * i]; ++i) {
        char a = g_image[2 * i], b = g_image[2 * i + 1]; bool good = true;
        if (a == '-') good = p[i] == 0xAB;
        else if (a == 't' || a == 'p') good = (i & 3) != 0 || (*(const unsigned long*)(p + i) != 0 && *(const unsigned long*)(p + i) != 0xABABABAB);
        else if (a != '*') { unsigned value; char text[3] = { a, b, 0 }; sscanf(text, "%x", &value); good = p[i] == value; }
        if (!good) { printf("byte +0x%x is %02x, not %c%c\n", i, p[i], a, b); return false; }
    }
    return true;
}
struct Call_CTCBase : public CTCBase {                         // protected functions: a derived class may name them
    static void OnSerialise_1(CTCBase* p) { void (CTCBase::*f)(CPersistContext &, bool) = &Call_CTCBase::OnSerialise; (p->*f)(*(CPersistContext*)g_blob, false); }
};
static void CallTable(NGraphicAppearance::CTCGraphicAppearanceSprite* p)                                    // every function of the class table but the destructor, in the order of the slots
{
    p->OnAppearanceDraw(*(NGraphicAppearance::CTCGraphicAppearance*)g_blob, *(NGraphicAppearance::CGraphicAppearanceDrawInfo const*)g_blob);
    p->OnAppearanceClear(); p->GetMeshesUsed(*(std::vector<NGraphicAppearance::CMeshInfo, std::allocator<NGraphicAppearance::CMeshInfo> >*)g_blob);
    static_cast<NGraphicAppearance::CAGraphicAppearanceComponent*>(p)->GetTexturesUsed(*(std::vector<long, std::allocator<long> >*)g_blob);
    p->IsAppearanceSentEveryRenderFrame(); Call_CTCBase::OnSerialise_1(p); static_cast<CTCBase*>(p)->OnRemove();
    static_cast<CTCBase*>(p)->ConstructFromParams(*(CTCParamsBase const*)g_blob); p->OnCreate(); static_cast<CTCBase*>(p)->InitialActivate();
    static_cast<CTCBase*>(p)->OnInitialActivate(); static_cast<CTCBase*>(p)->RenderUpdate(0.0f); p->HasFrameUpdate(); p->FrameUpdate();
    static_cast<CTCBase*>(p)->BulletTimeFrameUpdate();
    static_cast<CTCBase*>(p)->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo const*)g_blob);
    static_cast<CTCBase*>(p)->Copy(*(CTCBase const*)g_blob); static_cast<CTCBase*>(p)->OnDie(); static_cast<CTCBase*>(p)->OnKill();
    static_cast<CTCBase*>(p)->OnLevelUnload(); static_cast<CTCBase*>(p)->OnSetInLimbo(false); static_cast<CTCBase*>(p)->Validate(*(CCharString*)g_blob);
    static_cast<CTCBase*>(p)->IsFreeForDeletion(); static_cast<CTCBase*>(p)->IsSerialiseCreatable(); static_cast<CTCBase*>(p)->IsSerialisableForHeroState();
    p->GetInterfaceType(); p->GetClassTypeName(); static_cast<CTCBase*>(p)->IsComponentSerialisable(); static_cast<CTCBase*>(p)->IsDriver();
    static_cast<CTCBase*>(p)->IsCopyable(); static_cast<CTCBase*>(p)->GlobalUpdate(false);
    static_cast<CTCBase*>(p)->HandleMessage(*(NTCMessages::CMessageBase const*)g_blob);
}
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    At<void*>(g_thing, 0x64) = g_blob;                               // CThing::PTCGraphicAppearance
    void* p = malloc(sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite)); memset(p, 0xAB, sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    NGraphicAppearance::CTCGraphicAppearanceSprite* component = new (p) NGraphicAppearance::CTCGraphicAppearanceSprite(thing);
    CHECK((void*)component == p && sizeof(NGraphicAppearance::CTCGraphicAppearanceSprite) == 0x30 && strcmp(g_log, "base+0 register+c ") == 0);
    CHECK(ImageIs((const unsigned char*)p));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    CallTable(component);
    CHECK(strcmp(g_ran, "DDDPDBBBDBBBDDBBBBBBBBBBBDDBBBBB") == 0);
    g_log[0] = 0; g_quiet = false;
    delete component;
    CHECK(strcmp(g_log, "unregister+c base-0 delete ") == 0);
    if (g_fails) { printf("log %s\ntable %s\n", g_log, g_ran); return 1; }
    printf("0077c3e0_TEST PASS\n");
    return 0;
}
