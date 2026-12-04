#define EXERCISE_CAMERA_CONSTRUCTOR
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
static void require(bool ok) { if(!ok) { puts("0084e420_TEST FAIL"); exit(1); } }
template<class T> static T field(const void* object,unsigned int offset) {
    T x; memcpy(&x,static_cast<const char*>(object)+offset,sizeof(x)); return x;
}
int main() {
    static const float defaultFov = 0.2f;
    unsigned cases=0;
    for(unsigned has_def=0;has_def!=2;++has_def) for(unsigned seed=1;seed<=64;++seed) {
        unsigned long instance[sizeof(NCameraModes::FixtureMode)/4+4], manager[4], def_data[sizeof(CCameraModeDef)/4];
        memset(instance,0xe7,sizeof(instance)); memset(def_data,0,sizeof(def_data)); def_data[1]=seed;
        {
            CDefPointer<const CCameraModeDef> def;
            const CCameraModeDef* value=has_def?reinterpret_cast<const CCameraModeDef*>(def_data):0;
            memcpy(&def,&value,sizeof(value));
            NCameraModes::FixtureMode* mode = new(instance+2) NCameraModes::FixtureMode(*reinterpret_cast<CGameCameraManager*>(manager),def);
            require(field<float>(mode,4)==defaultFov && field<float>(mode,8)==0 && field<float>(mode,12)==0);
            require(field<void*>(mode,0x40)==manager && field<const CCameraModeDef*>(mode,0x44)==value);
            require(def_data[1]==seed+has_def && field<float>(mode,0x84)==defaultFov);
            require(!field<unsigned char>(mode,0xa0));
            for(unsigned off=0x88;off<0xa0;off+=4) require(field<float>(mode,off)==0);
            for(unsigned pi=0;pi<2;++pi) {
                unsigned base=pi?0x54:0x10;
                for(unsigned j=0;j<36;j+=4) require(field<float>(mode,base+j)==0);
                void** one=field<void**>(mode,base+36), **two=field<void**>(mode,base+40);
                require(one && two && one!=two && one[0]==one && one[1]==one && two[0]==two && two[1]==two);
                require(field<unsigned char>(mode,base+44)==1);
            }
            require(instance[0]==0xe7e7e7e7UL && instance[sizeof(instance)/4-1]==0xe7e7e7e7UL);
            mode->~FixtureMode();
            require(def_data[1]==seed);
            // The borrowed stack def retains the fixture's initial reference.
            value=0; memcpy(&def,&value,sizeof(value));
        }
        ++cases;
    }
    printf("0084e420_TEST PASS %u zero/nonzero-definition scenarios\n",cases);
    return 0;
}