#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "fable_assert.h"
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"
#include "stlport/fable_algorithm.h"

#include "engine/CGameCameraManager.h"
#include <stdio.h>
#include <stdlib.h>
namespace NCameraModes {
inline CBase::CBase(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& definition)
    : CameraManager(manager), PCameraModeDef(definition) {}
inline CBase::~CBase() {}
inline void CBase::OnCameraInsideObservedThing() { abort(); }
inline bool CBase::IsUseRightStickLookAround() const { abort(); return false; }
inline void CBase::PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0) const { abort(); }
inline bool CBase::IsShortenOnOcclusion() const { abort(); return false; }
inline bool CBase::IsRaiseUpOnHeroNearby() const { abort(); return false; }
inline bool CBase::IsStretchAroundHero() const { abort(); return false; }
inline bool CBase::IsAvoidLandscape() const { abort(); return false; }
inline bool CBase::IsFOVChange() const { abort(); return false; }
inline bool CBase::IsTrackMeleeOpponents() const { abort(); return false; }
inline bool CBase::IsTrackMeleeOpponentsAutoFOVChange() const { abort(); return false; }
inline bool CBase::IsFinished() const { abort(); return false; }
inline bool CBase::IsStringAndCage() const { abort(); return false; }
inline float CBase::GetObservedThingCurrentMeshHeight() const { abort(); return 0.0f; }
inline void CBase::Recentre() { abort(); }
#ifndef EXERCISE_CAMERA_SUBCOMPONENTS
inline void CBase::UpdateSubComponents()
{
    for (unsigned i = 0; i < SubComponents.size(); ++i)
        SubComponents[i]->FrameUpdate();
}
#endif
inline float CBase::GetDefaultFOV() const { abort(); return 0.0f; }
inline float CBase::GetDefaultRollAngle() const { abort(); return 0.0f; }
inline float CBase::GetDefaultObservedPositionZOffset() const { abort(); return 0.0f; }
#ifndef EXERCISE_CAMERA_RESET
inline void CBase::OnReset() { abort(); }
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


namespace NCameraModes {
CSubComponentBase::CSubComponentBase(CBase& owner, const CGameCameraManager& manager)
    : Owner(owner), CameraManager(manager) {}
CSubComponentBase::~CSubComponentBase() {}
void CSubComponentBase::Reset() { abort(); }

static unsigned int visits[64], visitCount, destructions;

class RecordingComponent : public CSubComponentBase {
public:
    RecordingComponent(CBase& owner, CGameCameraManager& manager, unsigned int id, ESubComponentType type)
        : CSubComponentBase(owner, manager), Id(id), Type(type) {}
    ~RecordingComponent() { ++destructions; }
    void FrameUpdate() {
        if (visitCount >= 64) abort();
        visits[visitCount++] = Id;
    }
    ESubComponentType GetType() const { return Type; }
private:
    unsigned int Id;
    ESubComponentType Type;
};
}

typedef CCountedPointer<NCameraModes::CSubComponentBase> Handle;
int main() {
    using namespace NCameraModes;
    CGameCameraManager manager;
    CDefPointer<const CCameraModeDef> definition;

    FixtureMode owner(manager,definition);
    for(unsigned seed=0; seed<4096; ++seed) {
        const int count = 1 + seed%15;
        unsigned started = 0, before = destructions;
        {
            Handle input[16];
            for(int i=0; i<count; ++i) {
                if ((seed >> (i%12)) & 1) {
                    input[i].Reset(new RecordingComponent(owner,manager,i,static_cast<ESubComponentType>(1)));
                    ++started;
                }
            }

            Handle* dest=static_cast<Handle*>(::operator new(16*sizeof(Handle)));
            int n=(seed/15)%(count+1);
            Handle* finish=std::__uninitialized_copy(input,input+n,dest,std::__false_type());
            if(finish!=dest+n) return 1;
            for(int j=0;j<n;++j) {
                if(input[j].Get()!=dest[j].Get()) return 2;
                if(input[j].GetReferenceCount()!=(input[j].Get()?2U:0U)) return 3;
            }
            while(finish!=dest) (--finish)->~Handle();
            ::operator delete(dest);
            for(int k=0;k<count;++k)
                if(input[k].GetReferenceCount()!=(input[k].Get()?1U:0U)) return 4;

        }
        if(destructions!=before+started) return 5;
    }
    puts("0084eb90_TEST PASS 4096 counted component ranges");
    return 0;
}
