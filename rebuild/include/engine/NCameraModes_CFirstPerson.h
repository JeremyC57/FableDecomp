#ifdef FABLE_RETAIL_CAMERA_FIRST_PERSON_PASS33
#ifndef FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
#define FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CFirstPerson : public CBase {
public:
    virtual void Update();
    virtual EMode GetModeType() const;
    virtual bool IsRaiseUpOnHeroNearby() const;
    virtual void OnInit();
    virtual void OnDie();
private:
    float OffsetHeight;
    float CylinderRadius;
    C3DVector Base;
    C3DVector PrincipleAxis;
    float Theta;
    float Phi;
    C2DVector RSVector;
};
}
#endif

#endif
