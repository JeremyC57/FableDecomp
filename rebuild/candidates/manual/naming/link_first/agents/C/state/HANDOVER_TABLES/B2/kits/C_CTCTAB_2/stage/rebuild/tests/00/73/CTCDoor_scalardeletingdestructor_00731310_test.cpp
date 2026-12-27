// Behaviour test for 0x00731310 CTCDoor::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the destructor calls in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_CUTSCENEPAUSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF349: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_CTOR
#define FABLE_RETAIL_VT_CTCDOOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDoorDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDoor.h"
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
ETCInterfaceType CTCDoor::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCDoor::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
void CTCDoor::OnCreate() { Ran('D'); }
void CTCDoor::OnInitialActivate() { Ran('D'); }
void CTCDoor::FrameUpdate() { Ran('D'); }
bool CTCDoor::HasFrameUpdate() const { Ran('D'); return false; }
void CTCDoor::BulletTimeFrameUpdate() { Ran('D'); }
void CTCDoor::OnSerialise(CPersistContext &, bool) { Ran('D'); }
bool CTCDoor::IsComponentSerialisable() const { Ran('D'); return false; }
void CTCDoor::Copy(const CTCBase &) { Ran('D'); }
struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; } g_def;       // slot 1 deletes, the count is at +4
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { CHECK((void*)this == (void*)g_obj); return *(const CGameDefinitionManager*)(g_blob + 1); }
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    CHECK((void*)this == (void*)(g_blob + 1)); sprintf(g_log + strlen(g_log), "def%lx ", index);
    CDefPointer<const CDefClassBase> result; *(Def**)&result = &g_def; ++g_def.references; return result;
}
template<> bool CDefClassBase::GetSubDef<CDoorDef>(CDefPointer<const CDoorDef>* out) const
{
    CHECK((void*)this == (void*)&g_def && g_def.references == 2 && *(void**)out == 0); Log("door", out); *(void**)out = g_blob; return true;
}
void CThing::SetCutscenePauseBehaviour(ECutsceneBehaviour behaviour) { CHECK((void*)this == (void*)g_thing); sprintf(g_log + strlen(g_log), "pause%d ", (int)behaviour); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    *(unsigned short*)(g_thing + 0x8c) = 0x21; g_def.references = 1;
    void* p = malloc(0x24); memset(p, 0xAB, 0x24); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCDoor(thing);
    g_log[0] = 0;
    component->~CTCBase();                                       // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "base-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    memset(p, 0xAB, 0x24); component = new (p) CTCDoor(thing);
    g_log[0] = 0;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "base-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("CLandscapeBackgroundPatch_00731310_TEST PASS\n");
    return 0;
}
