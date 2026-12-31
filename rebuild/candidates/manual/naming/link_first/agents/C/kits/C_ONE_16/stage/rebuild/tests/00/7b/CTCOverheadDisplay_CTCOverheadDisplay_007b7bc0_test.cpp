// Behaviour test for 0x007B7BC0 CTCOverheadDisplay::CTCOverheadDisplay(CThing&). It links the row's own object and runs its constructor, its class table and its deleting destructor.
// Expected values from Fable.exe: the members that the constructor sets, at their offsets; whose function stands in slots 1 to 27 of the class table 0x0126DA94
// (B = CTCBase, D = the class's own); the calls of the deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCOverheadDisplay.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x40];
static char* g_obj; static char g_log[1024];
static void Log(const char* what, const void* where)
{
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
static char g_ran[64]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 60) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Untouched(void* p, int from, int to) { for (int i = from; i < to; ++i) if (At<unsigned char>(p, i) != 0xAB) return false; return true; }
struct Node { Node* next; Node* prev; };
// The destructor 0x007B80B0 is in the row's object. It gives the sentinel nodes of the three lists back, the last list first; free is the hooked one of the program.
static void* g_node[3];
extern "C" void __cdecl free(void* p) { for (int i = 0; i < 3; ++i) if (p && p == g_node[i]) { g_node[i] = 0; sprintf(g_log + strlen(g_log), "node%d ", i); } }
static void Nodes(void* p) { for (int i = 0; i < 3; ++i) g_node[i] = ((void**)p)[3 + i]; }
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); }
// Every function of the base class, for the class table. Each notes that the base's own function ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::OnSerialise(CPersistContext&, bool) { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { Ran('B'); }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { Ran('B'); }
void CTCBase::Copy(const CTCBase&) { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCBase::Validate(CCharString&) const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { Ran('B'); }
CCharString::CCharString(const char*, long) { }
CCharString::~CCharString() { }
// Calls the table's functions 1 to 27 through the base class. OnSerialise is protected there: a derived class may name it.
struct Caller : public CTCBase {
    static void Serialise(CTCBase* p) { (p->*&Caller::OnSerialise)(*(CPersistContext*)g_blob, false); }
};
static void CallTable(CTCBase* p)
{
    Caller::Serialise(p); p->OnRemove(); p->ConstructFromParams(*(CTCParamsBase*)g_blob); p->OnCreate(); p->InitialActivate(); p->OnInitialActivate();
    p->RenderUpdate(0.0f); p->HasFrameUpdate(); p->FrameUpdate(); p->BulletTimeFrameUpdate();
    p->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo*)g_blob); p->Copy(*p); p->OnDie(); p->OnKill(); p->OnLevelUnload(); p->OnSetInLimbo(false);
    p->Validate(*(CCharString*)g_blob); p->IsFreeForDeletion(); p->IsSerialiseCreatable(); p->IsSerialisableForHeroState(); p->GetInterfaceType(); p->GetClassTypeName();
    p->IsComponentSerialisable(); p->IsDriver(); p->IsCopyable(); p->GlobalUpdate(false); p->HandleMessage(*(NTCMessages::CMessageBase*)g_blob);
}
// The class's own virtual functions, as FableWin.pdb declares them.
ETCInterfaceType CTCOverheadDisplay::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCOverheadDisplay::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
void CTCOverheadDisplay::OnCreate() { Ran('D'); }
void CTCOverheadDisplay::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &) { Ran('D'); }
bool CTCOverheadDisplay::HasFrameUpdate() const { Ran('D'); return false; }
void CTCOverheadDisplay::FrameUpdate() { Ran('D'); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(0x28); memset(p, 0xAB, 0x28); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCOverheadDisplay(thing);
    CHECK((void*)component == p && strcmp(g_log, "base+0 ") == 0);
    CHECK(At<void*>(p, 4) == (void*)g_thing);
    { Node* n = At<Node*>(p, 0xc); CHECK(n != 0 && n->next == n && n->prev == n && _msize(n) == 0x10); }
    { Node* n = At<Node*>(p, 0x10); CHECK(n != 0 && n->next == n && n->prev == n && _msize(n) == 0x10); }
    { Node* n = At<Node*>(p, 0x14); CHECK(n != 0 && n->next == n && n->prev == n && _msize(n) == 0x10); }
    CHECK(At<void*>(p, 0x18) == 0);
    CHECK(At<void*>(p, 0x1c) == 0);
    CHECK(At<void*>(p, 0x20) == 0);
    CHECK(At<void*>(p, 0x24) == 0);
    CallTable(component);
    CHECK(strcmp(g_ran, "BBBDBBBDDBDBBBBBBBBBDDBBBBB") == 0);
    g_log[0] = 0; Nodes(p);
    delete component;
    CHECK(strcmp(g_log, "node2 node1 node0 base-0 delete ") == 0);
    if (g_fails) { printf("log %s table %s\n", g_log, g_ran); return 1; }
    printf("007b7bc0_TEST PASS\n");
    return 0;
}
