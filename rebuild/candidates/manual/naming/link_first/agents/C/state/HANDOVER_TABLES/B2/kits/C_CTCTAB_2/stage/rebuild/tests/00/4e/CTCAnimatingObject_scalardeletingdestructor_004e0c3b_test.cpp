// Behaviour test for 0x004E0C3B CTCAnimatingObject::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the destructor calls in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE            // _List_base's constructor 0x004DB674 and destructor 0x004DB68F stay calls
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_MISSILE_COMPONENT_LIFETIMES_PASS31
#define FABLE_RETAIL_CTCANIMATINGOBJECT_VSLOTS
#define FABLE_RETAIL_CTCANIMATINGOBJECT_VSLOTS2
#define FABLE_RETAIL_VT_CTCANIMATINGOBJECT
class CThing;
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAnimatingObject.h"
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
// The class's own virtual functions, as FableWin.pdb declares them.
ETCInterfaceType CTCAnimatingObject::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCAnimatingObject::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
bool CTCAnimatingObject::HasFrameUpdate() const { Ran('D'); return false; }
void CTCAnimatingObject::FrameUpdate() { Ran('D'); }
void CTCAnimatingObject::BulletTimeFrameUpdate() { Ran('D'); }
void CTCAnimatingObject::OnInitialActivate() { Ran('D'); }
// Callees.
template<> std::_List_base<CAnimInit, std::allocator<CAnimInit > >::_List_base(const std::allocator<CAnimInit >&)
    : _M_node(std::allocator<std::_List_node<CAnimInit > >(), 0) { Log("list+", this); _M_node._M_data = (std::_List_node<CAnimInit >*)g_blob; }
template<> std::_List_base<CAnimInit, std::allocator<CAnimInit > >::~_List_base() { Log("list-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(0x18); memset(p, 0xAB, 0x18); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCAnimatingObject(thing);
    g_log[0] = 0;
    component->~CTCBase();                                       // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "list-14 base-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    memset(p, 0xAB, 0x18); component = new (p) CTCAnimatingObject(thing);
    g_log[0] = 0;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "list-14 base-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("AUTO_TINY_004e0c3b_TEST PASS\n");
    return 0;
}
