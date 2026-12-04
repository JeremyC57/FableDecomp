#define EXERCISE_CAMERA_SUBCOMPONENTS
#define FABLE_RETAIL_CAMERA_BASE_STATE_INIT
// Leaf: ??0CBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"

#include "engine/NCameraModes_CPhysicsLeaf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
namespace NCameraModes {
#ifndef EXERCISE_CAMERA_CONSTRUCTOR
CBase::CBase(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& definition)
    : CameraManager(manager), PCameraModeDef(definition) {}
#endif
CBase::~CBase() {}
void CBase::OnCameraInsideObservedThing() { abort(); }
bool CBase::IsUseRightStickLookAround() const { abort(); return false; }
void CBase::PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0) const { abort(); }
bool CBase::IsShortenOnOcclusion() const { abort(); return false; }
bool CBase::IsRaiseUpOnHeroNearby() const { abort(); return false; }
bool CBase::IsStretchAroundHero() const { abort(); return false; }
bool CBase::IsAvoidLandscape() const { abort(); return false; }
bool CBase::IsFOVChange() const { abort(); return false; }
bool CBase::IsTrackMeleeOpponents() const { abort(); return false; }
bool CBase::IsTrackMeleeOpponentsAutoFOVChange() const { abort(); return false; }
bool CBase::IsFinished() const { abort(); return false; }
bool CBase::IsStringAndCage() const { abort(); return false; }
float CBase::GetObservedThingCurrentMeshHeight() const { abort(); return 0.0f; }
void CBase::Recentre() { abort(); }
#ifndef EXERCISE_CAMERA_SUBCOMPONENTS
void CBase::UpdateSubComponents() { abort(); }
#endif
float CBase::GetDefaultFOV() const { abort(); return 0.0f; }
float CBase::GetDefaultRollAngle() const { abort(); return 0.0f; }
float CBase::GetDefaultObservedPositionZOffset() const { abort(); return 0.0f; }
#ifndef EXERCISE_CAMERA_RESET
void CBase::OnReset() { abort(); }
#endif
class FixtureMode : public CBase {
public:
    FixtureMode(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) : CBase(manager,def) {}
    void CallBaseReset() { CBase::OnReset(); }
    virtual void Update() { abort(); }
    virtual void OnInit() { abort(); }
    virtual void OnDie() { abort(); }
    virtual EMode GetModeType() const { abort(); return static_cast<EMode>(0); }
};
}

#ifdef EXERCISE_CAMERA_SUBCOMPONENTS
namespace NCameraModes {
CSubComponentBase::CSubComponentBase(CBase& owner,const CGameCameraManager& manager)
    : Owner(owner), CameraManager(manager) {}
CSubComponentBase::~CSubComponentBase() {}
void CSubComponentBase::Reset() { abort(); }
void CBase::AddSubComponent(CCountedPointer<CSubComponentBase> sub,bool) { SubComponents.push_back(sub); }
void CBase::RemoveSubComponent(ESubComponentType) { SubComponents.pop_back(); }
static unsigned visit[12], visits;
class RecordingComponent : public CSubComponentBase {
public:
    RecordingComponent(FixtureMode& camera,const CGameCameraManager& manager,unsigned value,bool shorten)
        : CSubComponentBase(camera,manager), mode(camera), id(value), dropLast(shorten) {}
    virtual void FrameUpdate() {
        if(visits>=12) abort();
        visit[visits++]=id;
        if(dropLast) mode.RemoveSubComponent(SUBCOMPONENT_TRACK);
    }
    virtual ESubComponentType GetType() const { return SUBCOMPONENT_TRACK; }
private:
    FixtureMode& mode;
    unsigned id;
    bool dropLast;
};
}
#endif

static unsigned runVirtuals()
{
    using namespace NCameraModes;
    unsigned cases=0;
    for(unsigned count=0; count<=8; ++count) for(unsigned shrink=0;shrink<2;++shrink)
        for(unsigned seed=0;seed<5;++seed) {
            unsigned long managerStorage[4]={0,0,0,0};
            CGameCameraManager& manager=*reinterpret_cast<CGameCameraManager*>(managerStorage);
            CDefPointer<const CCameraModeDef> definition;
            FixtureMode mode(manager,definition);
#ifdef EXERCISE_CAMERA_SUBCOMPONENTS
            unsigned expected=count-(count>1 && shrink ? 1 : 0);
            visits=0;
            for(unsigned i=0;i<count;++i)
                mode.AddSubComponent(CCountedPointer<CSubComponentBase>(new RecordingComponent(mode,manager,i+seed,count>1 && shrink && i==0)),false);
            mode.CBase::UpdateSubComponents();
            if(visits!=expected) abort();
            for(unsigned j=0;j<expected;++j) if(visit[j]!=j+seed) abort();
#endif
#ifdef EXERCISE_CAMERA_RESET
            unsigned char state[sizeof(mode)];
            memcpy(state,&mode,sizeof(mode));
            mode.CallBaseReset();
            if(memcmp(state,&mode,sizeof(mode)))abort();
#endif
            ++cases;
        }
    return cases;
}
int main() { if(runVirtuals()!=90) return 1; puts("0084d2c0_TEST PASS 90");return 0; }
