// Behaviour test for 0x004D8281 CTCCameraPointTrack::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the calls that the function makes, in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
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
class CTCCameraPointTrack : public CTCCameraPointShapeActivationBase {   // virtual functions: FableWin.pdb class record; members: Ego_r.pdb
public:
    CTCCameraPointTrack(CThing& thing);
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual void OnSerialseLeaf(CPersistContext &);
    virtual bool Validate(CCharString &) const;
protected:
    virtual void UpdateActiveCameraPosition();
    virtual C3DVector GetActiveCameraPosition() const;
public:
    float     CameraStringLength;                  // +0x40
    float     CameraCageRadius;                    // +0x44
    C3DVector DragCamPos;                          // +0x48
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
CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase(CThing& thing) : CTCCameraPointDefinitionBase(thing) { Instead("shape+", this); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCCameraPointDefinitionBase::FrameUpdate() { Ran('P'); }
C3DVector CTCCameraPointDefinitionBase::GetActiveCameraPosition() const { Ran('P'); return *(const C3DVector*)g_blob; }
C3DVector CTCCameraPointTrack::GetActiveCameraPosition() const { Ran('D'); return *(const C3DVector*)g_blob; }
ECameraPointType CTCCameraPointTrack::GetCameraPointType() const { Ran('D'); return (ECameraPointType)0; }
CCharString CTCCameraPointTrack::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCCameraPointDefinitionBase::GetInterfaceType() const { Ran('P'); return (ETCInterfaceType)0; }
void CTCCameraPointDefinitionBase::GetLeafDataFromWindow(CGuiVarTransferStruct const &) { Ran('P'); }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCCameraPointDefinitionBase::HasFrameUpdate() const { Ran('P'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCCameraPointDefinitionBase::IsComponentSerialisable() const { Ran('P'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCCameraPointDefinitionBase::IsHeroTheSubject() const { Ran('P'); return false; }
bool CTCCameraPointShapeActivationBase::IsLeafCriteriaMet() { Ran('P'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCCameraPointDefinitionBase::OnSerialise(CPersistContext &, bool) { Ran('P'); }
void CTCCameraPointDefinitionBase::OnSerialseLeaf(CPersistContext &) { Ran('P'); }
void CTCCameraPointTrack::OnSerialseLeaf(CPersistContext &) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void CTCCameraPointDefinitionBase::SetLeafDataInWindow(CGuiVarTransferStruct &) const { Ran('P'); }
void CTCCameraPointDefinitionBase::UpdateActiveCameraPosition() { Ran('P'); }
void CTCCameraPointTrack::UpdateActiveCameraPosition() { Ran('D'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
bool CTCCameraPointTrack::Validate(CCharString &) const { Ran('D'); return false; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { Log("string-", this); }
void CTCBase::FrameUpdate() { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCCameraPointDefinitionBase::IsLeafCriteriaMet() { Ran('P'); return false; }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCCameraPointTrack)); memset(p, 0xAB, sizeof(CTCCameraPointTrack)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCCameraPointTrack* component = new (p) CTCCameraPointTrack(thing);
    g_log[0] = 0; g_quiet = false;
    component->~CTCCameraPointTrack();                                          // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "base-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    g_quiet = false; g_log[0] = 0; memset(p, 0xAB, sizeof(CTCCameraPointTrack)); component = new (p) CTCCameraPointTrack(thing);
    g_log[0] = 0; g_quiet = false;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "base-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("AUTO_TINY_004d8281_TEST PASS\n");
    return 0;
}
