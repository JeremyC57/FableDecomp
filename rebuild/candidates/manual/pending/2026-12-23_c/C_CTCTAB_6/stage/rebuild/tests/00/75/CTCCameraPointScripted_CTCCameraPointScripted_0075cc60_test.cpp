// Behaviour test for 0x0075CC60 CTCCameraPointScripted::CTCCameraPointScripted(CThing&). It links the row's own object, runs the constructor, calls every function of the class table and deletes the object.
// Expected values from Fable.exe: the calls that the constructor makes and the bytes that it writes; the owner of each slot of the class table 0x01269C84; the calls of the
// deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset of the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#include "engine/CTCCameraPointGeneralCase.h"   // the base class with every virtual function
class CCharString;
enum EEditorPointAcquisionType { EDITOR_POINT_ACQUISITION_0 };
class CTCCameraPointScripted : public CTCCameraPointDefinitionBase {
public:
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual bool IsLeafCriteriaMet();
    virtual bool HasFrameUpdate() const;
    virtual void OnSerialseLeaf(CPersistContext &);
    virtual bool Validate(CCharString &) const;
 public:   // vtable 0x01269C84
    C3DVector StartPos;                                     // +0x40
    C3DVector EndPos;                                       // +0x4c
    C3DVector LookPos;                                      // +0x58
    C3DVector LookPosEnd;                                   // +0x64
    unsigned __int64 ThingUID;                              // +0x70
    EEditorPointAcquisionType PAT;                          // +0x78
    float TransitionTime;                                   // +0x7c
    bool LookDirSet;                                        // +0x80
    bool StartPosSet;                                       // +0x81
    bool EndPosSet;                                         // +0x82
    CTCCameraPointScripted(CThing& thing);
};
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
CTCCameraPointDefinitionBase::CTCCameraPointDefinitionBase(CThing& thing) : CTCBase(thing) { Instead("camera+", this); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCCameraPointDefinitionBase::FrameUpdate() { Ran('P'); }
C3DVector CTCCameraPointDefinitionBase::GetActiveCameraPosition() const { Ran('P'); return *(const C3DVector*)g_blob; }
ECameraPointType CTCCameraPointScripted::GetCameraPointType() const { Ran('D'); return (ECameraPointType)0; }
CCharString CTCCameraPointScripted::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCCameraPointDefinitionBase::GetInterfaceType() const { Ran('P'); return (ETCInterfaceType)0; }
void CTCCameraPointDefinitionBase::GetLeafDataFromWindow(CGuiVarTransferStruct const &) { Ran('P'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCCameraPointScripted::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCCameraPointDefinitionBase::IsComponentSerialisable() const { Ran('P'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCCameraPointDefinitionBase::IsHeroTheSubject() const { Ran('P'); return false; }
bool CTCCameraPointScripted::IsLeafCriteriaMet() { Ran('D'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCCameraPointDefinitionBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
void CTCCameraPointScripted::OnSerialseLeaf(CPersistContext &) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void CTCCameraPointDefinitionBase::SetLeafDataInWindow(CGuiVarTransferStruct &) const { Ran('P'); }
void CTCCameraPointDefinitionBase::UpdateActiveCameraPosition() { Ran('P'); }
bool CTCCameraPointScripted::Validate(CCharString &) const { Ran('D'); return false; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { Log("string-", this); }
void CTCBase::FrameUpdate() { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
bool CTCCameraPointDefinitionBase::HasFrameUpdate() const { Ran('P'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCCameraPointDefinitionBase::IsLeafCriteriaMet() { Ran('P'); return false; }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void CTCCameraPointDefinitionBase::OnSerialseLeaf(CPersistContext &) { Ran('P'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
// The object after the constructor, byte by byte: -- not written, tt a class table, pp a block of malloc, ** written by a base or member constructor (a stand-in here).
static const char g_image[] =
    "********************************"      // +0x0
    "********************************"      // +0x10
    "********************************"      // +0x20
    "********************************"      // +0x30
    "000000000000000000000000--------"      // +0x40
    "--------------------------------"      // +0x50
    "--------------------------------"      // +0x60
    "00000000000000000000000000000000"      // +0x70
    "000000----------";      // +0x80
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
struct Call_CTCCameraPointDefinitionBase : public CTCCameraPointDefinitionBase {                         // protected functions: a derived class may name them
    static void UpdateActiveCameraPosition_1(CTCCameraPointDefinitionBase* p) { void (CTCCameraPointDefinitionBase::*f)() = &Call_CTCCameraPointDefinitionBase::UpdateActiveCameraPosition; (p->*f)(); }
    static void GetActiveCameraPosition_1(CTCCameraPointDefinitionBase* p) { C3DVector (CTCCameraPointDefinitionBase::*f)() const = &Call_CTCCameraPointDefinitionBase::GetActiveCameraPosition; (p->*f)(); }
};
static void CallTable(CTCCameraPointScripted* p)                                    // every function of the class table but the destructor, in the order of the slots
{
    static_cast<CTCCameraPointDefinitionBase*>(p)->OnSerialise(*(CPersistContext*)g_blob, false); static_cast<CTCBase*>(p)->OnRemove();
    static_cast<CTCBase*>(p)->ConstructFromParams(*(CTCParamsBase const*)g_blob); static_cast<CTCBase*>(p)->OnCreate();
    static_cast<CTCBase*>(p)->InitialActivate(); static_cast<CTCBase*>(p)->OnInitialActivate(); static_cast<CTCBase*>(p)->RenderUpdate(0.0f);
    p->HasFrameUpdate(); static_cast<CTCCameraPointDefinitionBase*>(p)->FrameUpdate(); static_cast<CTCBase*>(p)->BulletTimeFrameUpdate();
    static_cast<CTCBase*>(p)->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo const*)g_blob);
    static_cast<CTCBase*>(p)->Copy(*(CTCBase const*)g_blob); static_cast<CTCBase*>(p)->OnDie(); static_cast<CTCBase*>(p)->OnKill();
    static_cast<CTCBase*>(p)->OnLevelUnload(); static_cast<CTCBase*>(p)->OnSetInLimbo(false); p->Validate(*(CCharString*)g_blob);
    static_cast<CTCBase*>(p)->IsFreeForDeletion(); static_cast<CTCBase*>(p)->IsSerialiseCreatable(); static_cast<CTCBase*>(p)->IsSerialisableForHeroState();
    static_cast<CTCCameraPointDefinitionBase*>(p)->GetInterfaceType(); p->GetClassTypeName();
    static_cast<CTCCameraPointDefinitionBase*>(p)->IsComponentSerialisable(); static_cast<CTCBase*>(p)->IsDriver(); static_cast<CTCBase*>(p)->IsCopyable();
    static_cast<CTCBase*>(p)->GlobalUpdate(false); static_cast<CTCBase*>(p)->HandleMessage(*(NTCMessages::CMessageBase const*)g_blob); p->GetCameraPointType();
    p->IsLeafCriteriaMet(); static_cast<CTCCameraPointDefinitionBase*>(p)->IsHeroTheSubject();
    static_cast<CTCCameraPointDefinitionBase*>(p)->SetLeafDataInWindow(*(CGuiVarTransferStruct*)g_blob);
    static_cast<CTCCameraPointDefinitionBase*>(p)->GetLeafDataFromWindow(*(CGuiVarTransferStruct const*)g_blob); p->OnSerialseLeaf(*(CPersistContext*)g_blob);
    Call_CTCCameraPointDefinitionBase::UpdateActiveCameraPosition_1(p); Call_CTCCameraPointDefinitionBase::GetActiveCameraPosition_1(p);
}
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCCameraPointScripted)); memset(p, 0xAB, sizeof(CTCCameraPointScripted)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCCameraPointScripted* component = new (p) CTCCameraPointScripted(thing);
    CHECK((void*)component == p && sizeof(CTCCameraPointScripted) == 0x88 && strcmp(g_log, "camera+0 ") == 0);
    CHECK(ImageIs((const unsigned char*)p));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    CallTable(component);
    CHECK(strcmp(g_ran, "PBBBBBBDPBBBBBBBDBBBPDPBBBBDDPPPDPP") == 0);
    g_log[0] = 0; g_quiet = false;
    delete component;
    CHECK(strcmp(g_log, "base-0 delete ") == 0);
    if (g_fails) { printf("log %s\ntable %s\n", g_log, g_ran); return 1; }
    printf("0075cc60_TEST PASS\n");
    return 0;
}
