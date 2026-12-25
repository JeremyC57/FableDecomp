// Behaviour test for 0x007156B0 CTCScriptedControl::CTCScriptedControl(CThing&). It links the row's own object and runs its constructor, its class table and its deleting destructor.
// Expected values from Fable.exe: the members that the constructor sets, at their offsets; whose function stands in slots 1 to 27 of the class table 0x012658E4
// (B = CTCBase, D = the class's own); the calls of the deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; enum ETCInterfaceType;
class CScriptGameResourceObjectScriptedThing;
#pragma pack(pop)
template<class T>
struct CRetailList {                                        // retail std::list: one sentinel pointer
    struct node { node* next; node* prev; T value; };
    node* head;
    CRetailList() : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
};
struct SCountedActionPointer { void* m_pObject; void* m_pBlock; };   // CCountedPointer<CTCScriptedControl::CActionBase>
struct SAttitudeTag { long m_tag; long m_attitude; };              // pair<long, EConversationAttitude>
class CTCScriptedControl : public CTCBase {
public:
    virtual ~CTCScriptedControl();   // the compiler's own in both PDBs; a call in the deleting destructor 0x00719C50, so its home 0x00719C70 is only declared here
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnDie();
    virtual void OnKill();
 public:                 // vtable 0x012658E4
    CIntelligentPointer<CScriptGameResourceObjectScriptedThing>                PScriptHandleImp;    // +0x0c
    CRetailList<SCountedActionPointer> PActionList;         // +0x14
    bool                               Locked;              // +0x18
    long                               ScriptAIPriority;    // +0x1c EScriptAIPriority
    CRetailList<SAttitudeTag>          AttitudeTags;        // +0x20
    CTCScriptedControl(CThing& thing);
};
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
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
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
ETCInterfaceType CTCScriptedControl::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCScriptedControl::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
void CTCScriptedControl::OnDie() { Ran('D'); }
void CTCScriptedControl::OnKill() { Ran('D'); }
// Callees.
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
CTCScriptedControl::~CTCScriptedControl() { Log("own-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(0x24); memset(p, 0xAB, 0x24); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCScriptedControl(thing);
    CHECK((void*)component == p && strcmp(g_log, "base+0 ptr+c ") == 0);
    CHECK(At<void*>(p, 4) == (void*)g_thing);
    { Node* n = At<Node*>(p, 0x14); CHECK(n != 0 && n->next == n && n->prev == n && _msize(n) == 0x10); }
    CHECK(At<bool>(p, 0x18) == 0);
    CHECK(At<long>(p, 0x1c) == 0);
    { Node* n = At<Node*>(p, 0x20); CHECK(n != 0 && n->next == n && n->prev == n && _msize(n) == 0x10); }
    CallTable(component);
    CHECK(strcmp(g_ran, "BBBBBBBBBBBBDDBBBBBBDDBBBBB") == 0);
    g_log[0] = 0;
    delete component;
    CHECK(strcmp(g_log, "own-0 ptr-c base-0 delete ") == 0);
    if (g_fails) { printf("log %s table %s\n", g_log, g_ran); return 1; }
    printf("007156b0_TEST PASS\n");
    return 0;
}
