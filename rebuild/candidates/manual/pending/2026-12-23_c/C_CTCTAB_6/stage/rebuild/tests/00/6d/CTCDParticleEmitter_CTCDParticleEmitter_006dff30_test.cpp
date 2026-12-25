// Behaviour test for 0x006DFF30 CTCDParticleEmitter::CTCDParticleEmitter(CThing&). It links the row's own object, runs the constructor, calls every function of the class table and deletes the object.
// Expected values from Fable.exe: the calls that the constructor makes and the bytes that it writes; the owner of each slot of the class table 0x0125FEEC; the calls of the
// deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset of the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer();
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<NParticleEngine::CParticleEmitter>) == 8);
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDParticleEmitter.h"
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
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }
CCharString::CCharString() { Log("string+", this); }
CTCDriverBase::CTCDriverBase(CThing& thing) : CTCBase(thing) { Instead("driver+", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
CTCDParticleEmitter::~CTCDParticleEmitter() { Log("own-", this); g_quiet = true; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCDParticleEmitter::CreateAdditionalTCs() { Ran('D'); }
void CTCDParticleEmitter::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('D'); }
void CTCDParticleEmitter::FrameUpdate() { Ran('D'); }
CCharString CTCDParticleEmitter::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCDParticleEmitter::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCDParticleEmitter::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCDParticleEmitter::IsComponentSerialisable() const { Ran('D'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCDriverBase::IsDriver() const { Ran('P'); return false; }
bool CTCDParticleEmitter::IsDriverType(long) const { Ran('D'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCDParticleEmitter::OnCreate() { Ran('D'); }
void CTCDParticleEmitter::OnDie() { Ran('D'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCDParticleEmitter::OnKill() { Ran('D'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCDParticleEmitter::OnSerialise(CPersistContext &, bool) { Ran('D'); }
void CTCDParticleEmitter::OnSetInLimbo(bool) { Ran('D'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { Log("string-", this); }
void CTCDriverBase::CreateAdditionalTCs() { Ran('P'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCDriverBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('P'); }
void CTCBase::FrameUpdate() { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
// The object after the constructor, byte by byte: -- not written, tt a class table, pp a block of malloc, ** written by a base or member constructor (a stand-in here).
static const char g_image[] =
    "********************************"      // +0x0
    "00000000************************"      // +0x10
    "********00000000********00000000"      // +0x20
    "00000000ffffffff0000000000000000"      // +0x30
    "0000000030a8----";      // +0x40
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
static void CallTable(CTCDParticleEmitter* p)                                    // every function of the class table but the destructor, in the order of the slots
{
    p->OnSerialise(*(CPersistContext*)g_blob, false); static_cast<CTCBase*>(p)->OnRemove();
    static_cast<CTCBase*>(p)->ConstructFromParams(*(CTCParamsBase const*)g_blob); p->OnCreate(); static_cast<CTCBase*>(p)->InitialActivate();
    static_cast<CTCBase*>(p)->OnInitialActivate(); static_cast<CTCBase*>(p)->RenderUpdate(0.0f); p->HasFrameUpdate(); p->FrameUpdate();
    static_cast<CTCBase*>(p)->BulletTimeFrameUpdate(); p->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo const*)g_blob);
    static_cast<CTCBase*>(p)->Copy(*(CTCBase const*)g_blob); p->OnDie(); p->OnKill(); static_cast<CTCBase*>(p)->OnLevelUnload(); p->OnSetInLimbo(false);
    static_cast<CTCBase*>(p)->Validate(*(CCharString*)g_blob); static_cast<CTCBase*>(p)->IsFreeForDeletion(); static_cast<CTCBase*>(p)->IsSerialiseCreatable();
    static_cast<CTCBase*>(p)->IsSerialisableForHeroState(); p->GetInterfaceType(); p->GetClassTypeName(); p->IsComponentSerialisable();
    static_cast<CTCDriverBase*>(p)->IsDriver(); static_cast<CTCBase*>(p)->IsCopyable(); static_cast<CTCBase*>(p)->GlobalUpdate(false);
    static_cast<CTCBase*>(p)->HandleMessage(*(NTCMessages::CMessageBase const*)g_blob); p->IsDriverType(0); p->CreateAdditionalTCs();
}
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCDParticleEmitter)); memset(p, 0xAB, sizeof(CTCDParticleEmitter)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCDParticleEmitter* component = new (p) CTCDParticleEmitter(thing);
    CHECK((void*)component == p && sizeof(CTCDParticleEmitter) == 0x48 && strcmp(g_log, "driver+0 string+c ptr+14 ptr+1c string+28 ") == 0);
    CHECK(ImageIs((const unsigned char*)p));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    CallTable(component);
    CHECK(strcmp(g_ran, "DBBDBBBDDBDBDDBDBBBBDDDPBBBDD") == 0);
    g_log[0] = 0; g_quiet = false;
    delete component;
    CHECK(strcmp(g_log, "own-0 delete ") == 0);
    if (g_fails) { printf("log %s\ntable %s\n", g_log, g_ran); return 1; }
    printf("006dff30_TEST PASS\n");
    return 0;
}
