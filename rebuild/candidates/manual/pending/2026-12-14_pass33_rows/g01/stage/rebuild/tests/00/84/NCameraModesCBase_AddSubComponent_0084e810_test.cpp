#define FABLE_TEST_LINK_SUBJECT
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
// Leaf: ?AddSubComponent@CBase@NCameraModes@@QAEXV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@_N@Z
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
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#include "fable_assert.h"
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"
#include "stlport/fable_algorithm.h"

#include "engine/CGameCameraManager.h"
#include <stdio.h>
#ifdef EXERCISE_CAMERA_SUBCOMPONENTS
template<> void FABLE_FASTCALL CCountedPointer<NCameraModes::CSubComponentBase>::DeleteData(void*);
#endif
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
static unsigned int nextChoice(unsigned int& state) {
    state = 1664525U * state + 1013904223U;
    return state >> 11;
}

int main() {
    using namespace NCameraModes;
    CGameCameraManager manager;
    CDefPointer<const CCameraModeDef> definition;
    for (unsigned int seed = 0; seed != 2048; ++seed) {
        unsigned int state = seed + 1, count = 0;
        unsigned int expected[64], types[8], references[8] = {0};
        unsigned int previousDestructions = destructions;
        {
            CCountedPointer<CSubComponentBase> handles[8];
            {
                FixtureMode mode(manager, definition);
                for (unsigned int j = 0; j != 8; ++j) {
                    types[j] = 1 + nextChoice(state) % 6;
                    handles[j].Reset(new RecordingComponent(mode, manager, j, static_cast<ESubComponentType>(types[j])));
                }
                for (unsigned int step = 0; step != 32; ++step) {
                    unsigned int id = nextChoice(state) % 9;
                    bool replace = (nextChoice(state) & 1) != 0;
                    if (id == 8) {
                        mode.AddSubComponent(CCountedPointer<CSubComponentBase>(), replace);
                    } else {
                        if (replace) {
                            unsigned int k = 0;
                            while (k < count && types[expected[k]] != types[id]) ++k;
                            if (k < count) {
                                --references[expected[k]];
                                --count;
                                for (; k < count; ++k) expected[k] = expected[k+1];
                            }
                        }
                        expected[count++] = id;
                        ++references[id];
                        mode.AddSubComponent(handles[id], replace);
                    }
                    visitCount = 0;
                    mode.CBase::UpdateSubComponents();
                    if (count != visitCount) return 1;
                    for (unsigned int k = 0; k < count; ++k)
                        if (expected[k] != visits[k]) return 2;
                    for (unsigned int k = 0; k != 8; ++k)
                        if (handles[k].GetReferenceCount() != references[k]+1) return 3;
                }
            }
            for (unsigned int k = 0; k != 8; ++k)
                if (handles[k].GetReferenceCount() != 1) return 4;
        }
        if (destructions != previousDestructions+8) return 5;
    }
    puts("0084e810_TEST PASS 2048 sequences, 65536 updates, 16384 component destructions");
    return 0;
}
